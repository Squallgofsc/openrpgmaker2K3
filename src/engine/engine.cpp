#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QKeyEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QRegularExpression>
#include <QXmlStreamReader>
#include "engine.h"

Engine::Engine(QWidget *parent) : QWidget(parent)
{
	setFocusPolicy(Qt::StrongFocus);
	resize(800, 600);
}

QString Engine::errorString() const
{
	return error;
}

bool Engine::loadProject(const QString &path)
{
	projectPath = QDir(path).absolutePath();
	globalDataPath = QCoreApplication::applicationDirPath() + "/data";
	if (!QDir(globalDataPath).exists())
		globalDataPath = QDir::current().absolutePath() + "/data";
	maps.clear();
	tilesets.clear();
	imageCache.clear();
	error.clear();
	if (!loadSystem() || !loadTilesets() || !loadMaps())
		return false;
	if (maps.isEmpty())
	{
		error = QString("No maps found in \"%1/maps\".").arg(projectPath);
		return false;
	}
	currentMapIndex = 0;
	for (int i = 0; i < maps.size(); ++i)
	{
		if (maps[i].id == startMapID)
		{
			currentMapIndex = i;
			break;
		}
	}
	MapData *map = currentMap();
	playerX = qBound(0, startX, map->width - 1);
	playerY = qBound(0, startY, map->height - 1);
	updateWindowTitle();
	return true;
}

bool Engine::loadSystem()
{
	QFile file(projectPath + "/system.xml");
	if (!file.exists())
		return true;
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		error = QString("Failed to open \"%1\".").arg(file.fileName());
		return false;
	}
	QXmlStreamReader reader(&file);
	while (!reader.atEnd())
	{
		reader.readNext();
		if (reader.isStartElement() && reader.name() == "party")
		{
			startMapID = reader.attributes().value("mapID").toString().toInt();
			startX = reader.attributes().value("x").toString().toInt();
			startY = reader.attributes().value("y").toString().toInt();
		}
	}
	if (reader.hasError())
	{
		error = QString("%1:%2: %3").arg(file.fileName()).arg(reader.lineNumber()).arg(reader.errorString());
		return false;
	}
	return true;
}

bool Engine::loadTilesets()
{
	QDir directory(projectPath + "/tilesets");
	const QStringList files = directory.entryList(QStringList() << "*.xml", QDir::Files, QDir::Name);
	for (const QString &fileName : files)
	{
		Tileset tileset;
		if (!readTileset(directory.absoluteFilePath(fileName), tileset))
			return false;
		tilesets.append(tileset);
	}
	return true;
}

bool Engine::readTileset(const QString &fileName, Tileset &tileset)
{
	QFile file(fileName);
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		error = QString("Failed to open \"%1\".").arg(fileName);
		return false;
	}
	QXmlStreamReader reader(&file);
	while (!reader.atEnd())
	{
		reader.readNext();
		if (!reader.isStartElement())
			continue;
		if (reader.name() == "openrpgmaker-tileset")
			tileset.name = reader.attributes().value("name").toString();
		else if (reader.name() == "tile")
			tileset.tileFiles.append(resolveResource(reader.attributes().value("file").toString()));
	}
	if (reader.hasError())
	{
		error = QString("%1:%2: %3").arg(fileName).arg(reader.lineNumber()).arg(reader.errorString());
		return false;
	}
	return true;
}

bool Engine::loadMaps()
{
	QDir directory(projectPath + "/maps");
	const QStringList files = directory.entryList(QStringList() << "*.xml", QDir::Files, QDir::Name);
	for (const QString &fileName : files)
	{
		MapData map;
		map.id = maps.size();
		if (!readMap(directory.absoluteFilePath(fileName), map))
			return false;
		maps.append(map);
	}
	return true;
}

bool Engine::readMap(const QString &fileName, MapData &map)
{
	QFile file(fileName);
	if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
	{
		error = QString("Failed to open \"%1\".").arg(fileName);
		return false;
	}
	QXmlStreamReader reader(&file);
	while (!reader.atEnd())
	{
		reader.readNext();
		if (!reader.isStartElement())
			continue;
		if (reader.name() == "openrpgmaker-map")
		{
			map.name = reader.attributes().value("name").toString();
			map.width = reader.attributes().value("width").toString().toInt();
			map.height = reader.attributes().value("height").toString().toInt();
		}
		else if (reader.name() == "layer")
		{
			Layer layer;
			layer.name = reader.attributes().value("name").toString();
			layer.visible = reader.attributes().value("visible").toString() != "false";
			const QString text = reader.readElementText();
			if (!decodeLayer(text, map.width, map.height, layer))
				return false;
			map.layers.append(layer);
		}
	}
	if (reader.hasError())
	{
		error = QString("%1:%2: %3").arg(fileName).arg(reader.lineNumber()).arg(reader.errorString());
		return false;
	}
	if (map.width <= 0 || map.height <= 0)
	{
		error = QString("Invalid map dimensions in \"%1\".").arg(fileName);
		return false;
	}
	return true;
}

bool Engine::decodeLayer(const QString &text, int width, int height, Layer &layer)
{
	QString encoded = text;
	encoded.remove(QRegularExpression("\\s"));
	if (encoded.size() % 24 != 0)
	{
		error = QString("Invalid encoded layer data (length %1 is not a multiple of 24).").arg(encoded.size());
		return false;
	}
	for (int offset = 0; offset < encoded.size(); offset += 24)
	{
		const QByteArray decoded = QByteArray::fromBase64(encoded.mid(offset, 24).toLatin1());
		if (decoded.size() < 18)
		{
			error = QString("Invalid tile data at offset %1.").arg(offset);
			return false;
		}
		TileRef tile;
		tile.passability = (static_cast<unsigned int>(static_cast<quint8>(decoded[0])) << 16)
			| (static_cast<unsigned int>(static_cast<quint8>(decoded[1])) << 8)
			| static_cast<quint8>(decoded[2]);
		for (int phase = 0; phase < 24; ++phase)
		{
			const quint8 packed = static_cast<quint8>(decoded[3 + phase / 2]);
			tile.phaseDirections[phase] = (phase % 2 == 0) ? (packed >> 4) : (packed & 0x0F);
		}
		tile.tilesetID = static_cast<quint8>(decoded[15]);
		tile.tileID = static_cast<quint8>(decoded[16]);
		tile.flags = static_cast<quint8>(decoded[17]);
		layer.tiles.append(tile);
	}
	if (layer.tiles.size() != width * height)
	{
		error = QString("Layer \"%1\" contains %2 tiles; expected %3.").arg(layer.name).arg(layer.tiles.size()).arg(width * height);
		return false;
	}
	return true;
}

QString Engine::resolveResource(const QString &path) const
{
	if (path.isEmpty())
		return QString();
	if (path.startsWith("local::"))
		return projectPath + path.mid(7);
	if (path.startsWith("global::"))
		return globalDataPath + path.mid(8);
	if (QDir::isAbsolutePath(path))
		return path;
	return projectPath + "/" + path;
}

QImage Engine::tileImage(int tilesetID, int tileID)
{
	if (tilesetID < 0 || tilesetID >= tilesets.size())
		return QImage();
	const Tileset &tileset = tilesets[tilesetID];
	if (tileID < 0 || tileID >= tileset.tileFiles.size())
		return QImage();
	const QString &fileName = tileset.tileFiles[tileID];
	if (!imageCache.contains(fileName))
		imageCache.insert(fileName, QImage(fileName));
	return imageCache.value(fileName);
}

Engine::MapData *Engine::currentMap()
{
	if (currentMapIndex < 0 || currentMapIndex >= maps.size())
		return nullptr;
	return &maps[currentMapIndex];
}

const Engine::MapData *Engine::currentMap() const
{
	if (currentMapIndex < 0 || currentMapIndex >= maps.size())
		return nullptr;
	return &maps[currentMapIndex];
}

void Engine::updateWindowTitle()
{
	const MapData *map = currentMap();
	if (map != nullptr)
		setWindowTitle(QString("%1 — Open RPG Maker 2K3 Engine [arrows: move, Tab: map, Esc: quit]").arg(map->name));
}

bool Engine::canMove(int dx, int dy) const
{
	const MapData *map = currentMap();
	if (map == nullptr || map->layers.size() != 1)
		return true;
	int direction = 0;
	if (dx == -1 && dy == 0)
		direction = 0x8;
	else if (dx == 1 && dy == 0)
		direction = 0x2;
	else if (dx == 0 && dy == -1)
		direction = 0x1;
	else if (dx == 0 && dy == 1)
		direction = 0x4;
	else
		return false;
	const int targetX = playerX + dx;
	const int targetY = playerY + dy;
	if (targetX < 0 || targetX >= map->width || targetY < 0 || targetY >= map->height)
		return false;
	const Layer &layer = map->layers[0];
	const TileRef &source = layer.tiles[playerY * map->width + playerX];
	const TileRef &target = layer.tiles[targetY * map->width + targetX];
	if ((source.passability & 1) == 0 || (target.passability & 1) == 0)
		return false;
	int oppositeDirection = 0;
	if (direction == 0x1)
		oppositeDirection = 0x4;
	else if (direction == 0x2)
		oppositeDirection = 0x8;
	else if (direction == 0x4)
		oppositeDirection = 0x1;
	else
		oppositeDirection = 0x2;
	return (source.phaseDirections[0] & direction) != 0
		&& (target.phaseDirections[0] & oppositeDirection) != 0;
}

void Engine::movePlayer(int dx, int dy)
{
	MapData *map = currentMap();
	if (map == nullptr || !canMove(dx, dy))
		return;
	playerX = qBound(0, playerX + dx, map->width - 1);
	playerY = qBound(0, playerY + dy, map->height - 1);
	update();
}

void Engine::changeMap(int delta)
{
	if (maps.isEmpty())
		return;
	currentMapIndex = (currentMapIndex + delta + maps.size()) % maps.size();
	playerX = 0;
	playerY = 0;
	updateWindowTitle();
	update();
}

void Engine::keyPressEvent(QKeyEvent *event)
{
	switch (event->key())
	{
		case Qt::Key_Left:
			movePlayer(-1, 0);
			return;
		case Qt::Key_Right:
			movePlayer(1, 0);
			return;
		case Qt::Key_Up:
			movePlayer(0, -1);
			return;
		case Qt::Key_Down:
			movePlayer(0, 1);
			return;
		case Qt::Key_Tab:
			changeMap((event->modifiers() & Qt::ShiftModifier) ? -1 : 1);
			return;
		case Qt::Key_Escape:
			close();
			return;
		default:
			QWidget::keyPressEvent(event);
	}
}

void Engine::paintEvent(QPaintEvent *event)
{
	Q_UNUSED(event);
	QPainter painter(this);
	painter.fillRect(rect(), QColor(24, 24, 24));
	const MapData *map = currentMap();
	if (map == nullptr)
		return;
	const int tileSize = 32;
	const int mapWidth = map->width * tileSize;
	const int mapHeight = map->height * tileSize;
	int offsetX = (width() - mapWidth) / 2;
	int offsetY = (height() - mapHeight) / 2;
	if (mapWidth > width())
		offsetX = qBound(width() - mapWidth, width() / 2 - playerX * tileSize - tileSize / 2, 0);
	if (mapHeight > height())
		offsetY = qBound(height() - mapHeight, height() / 2 - playerY * tileSize - tileSize / 2, 0);
	for (int layerID = 0; layerID < map->layers.size(); ++layerID)
	{
		const Layer &layer = map->layers[layerID];
		if (!layer.visible)
			continue;
		for (int y = 0; y < map->height; ++y)
		{
			for (int x = 0; x < map->width; ++x)
			{
				const TileRef &tile = layer.tiles[y * map->width + x];
				const QImage image = tileImage(tile.tilesetID, tile.tileID);
				if (!image.isNull())
					painter.drawImage(QRect(offsetX + x * tileSize, offsetY + y * tileSize, tileSize, tileSize), image);
			}
		}
	}
	const QRect playerRect(offsetX + playerX * tileSize + 4, offsetY + playerY * tileSize + 4, tileSize - 8, tileSize - 8);
	painter.fillRect(playerRect, QColor(220, 50, 50, 150));
	painter.setPen(QPen(Qt::white, 2));
	painter.drawRect(playerRect);
}
