#include <QApplication>
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QKeyEvent>
#include <QPixmap>
#include <QTemporaryDir>
#include "engine.h"

static bool writeFile(const QString &fileName, const QByteArray &content)
{
	QFile file(fileName);
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return false;
	return file.write(content) == content.size();
}

static QByteArray encodedTile(bool passable, unsigned char directions)
{
	QByteArray data(18, '\0');
	data[2] = passable ? 1 : 0;
	for (int phase = 0; phase < 24; ++phase)
	{
		const int index = 3 + phase / 2;
		quint8 packed = static_cast<quint8>(data[index]);
		const quint8 value = phase == 0 ? directions : 0;
		if (phase % 2 == 0)
			packed = (packed & 0x0F) | (value << 4);
		else
			packed = (packed & 0xF0) | (value & 0x0F);
		data[index] = static_cast<char>(packed);
	}
	data[17] = static_cast<char>(0xFF);
	return data.toBase64();
}

static bool writeCollisionProject(const QString &path, const QVector<QByteArray> &tiles)
{
	if (!QDir().mkpath(path + QStringLiteral("/maps")))
		return false;
	QByteArray mapXml("<openrpgmaker-map name=\"Collision\" width=\"3\" height=\"3\"><layer name=\"Main\">");
	for (const QByteArray &tile : tiles)
		mapXml += tile;
	mapXml += "</layer></openrpgmaker-map>";
	if (!writeFile(path + QStringLiteral("/maps/map0000.xml"), mapXml))
		return false;
	const QByteArray systemXml("<openrpgmaker-system><startLocations><party mapID=\"0\" x=\"1\" y=\"1\"/></startLocations></openrpgmaker-system>");
	return writeFile(path + QStringLiteral("/system.xml"), systemXml);
}

static bool sendKey(Engine &engine, int key)
{
	QKeyEvent event(QEvent::KeyPress, key, Qt::NoModifier);
	QApplication::sendEvent(&engine, &event);
	return true;
}

static bool checkPosition(const Engine &engine, int x, int y)
{
	if (engine.getPlayerX() == x && engine.getPlayerY() == y)
		return true;
	qCritical() << "Unexpected player position" << engine.getPlayerX() << engine.getPlayerY() << "expected" << x << y;
	return false;
}

static bool checkValidProject(const QString &dataPath)
{
	Engine engine;
	if (!engine.loadProject(dataPath))
	{
		qCritical() << "Cannot load bundled project" << engine.errorString();
		return false;
	}
	engine.show();
	QApplication::processEvents();
	QKeyEvent right(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);
	QApplication::sendEvent(&engine, &right);
	if (!checkPosition(engine, 10, 5))
		return false;
	QKeyEvent tab(QEvent::KeyPress, Qt::Key_Tab, Qt::NoModifier);
	QApplication::sendEvent(&engine, &tab);
	QKeyEvent reverseTab(QEvent::KeyPress, Qt::Key_Tab, Qt::ShiftModifier);
	QApplication::sendEvent(&engine, &reverseTab);
	QApplication::processEvents();
	if (engine.grab().isNull())
	{
		qCritical() << "Engine rendered a null frame";
		return false;
	}
	QKeyEvent escape(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
	QApplication::sendEvent(&engine, &escape);
	if (engine.isVisible())
	{
		qCritical() << "Escape did not close the engine";
		return false;
	}
	return true;
}

static bool checkCollisions()
{
	{
		QTemporaryDir temporary;
		QVector<QByteArray> tiles;
		for (int i = 0; i < 9; ++i)
			tiles.append(encodedTile(true, 0xF));
		if (!temporary.isValid() || !writeCollisionProject(temporary.path(), tiles))
			return false;
		Engine engine;
		if (!engine.loadProject(temporary.path()) || !checkPosition(engine, 1, 1))
			return false;
		sendKey(engine, Qt::Key_Right);
		if (!checkPosition(engine, 2, 1))
			return false;
		sendKey(engine, Qt::Key_Left);
		if (!checkPosition(engine, 1, 1))
			return false;
		sendKey(engine, Qt::Key_Up);
		if (!checkPosition(engine, 1, 0))
			return false;
		sendKey(engine, Qt::Key_Up);
		if (!checkPosition(engine, 1, 0))
			return false;
		sendKey(engine, Qt::Key_Down);
		if (!checkPosition(engine, 1, 1))
			return false;
		sendKey(engine, Qt::Key_Left);
		if (!checkPosition(engine, 0, 1))
			return false;
		sendKey(engine, Qt::Key_Left);
		if (!checkPosition(engine, 0, 1))
			return false;
	}
	{
		QTemporaryDir temporary;
		QVector<QByteArray> tiles;
		for (int i = 0; i < 9; ++i)
			tiles.append(encodedTile(true, 0xF));
		tiles[5] = encodedTile(true, 0x0);
		if (!temporary.isValid() || !writeCollisionProject(temporary.path(), tiles))
			return false;
		Engine engine;
		if (!engine.loadProject(temporary.path()))
			return false;
		sendKey(engine, Qt::Key_Right);
		if (!checkPosition(engine, 1, 1))
			return false;
		sendKey(engine, Qt::Key_Left);
		if (!checkPosition(engine, 0, 1))
			return false;
	}
	{
		QTemporaryDir temporary;
		QVector<QByteArray> tiles;
		for (int i = 0; i < 9; ++i)
			tiles.append(encodedTile(true, 0xF));
		tiles[4] = encodedTile(true, 0x0);
		if (!temporary.isValid() || !writeCollisionProject(temporary.path(), tiles))
			return false;
		Engine engine;
		if (!engine.loadProject(temporary.path()))
			return false;
		sendKey(engine, Qt::Key_Right);
		if (!checkPosition(engine, 1, 1))
			return false;
		sendKey(engine, Qt::Key_Left);
		if (!checkPosition(engine, 1, 1))
			return false;
	}
	{
		QTemporaryDir temporary;
		QVector<QByteArray> tiles;
		for (int i = 0; i < 9; ++i)
			tiles.append(encodedTile(true, 0xF));
		tiles[5] = encodedTile(false, 0xF);
		if (!temporary.isValid() || !writeCollisionProject(temporary.path(), tiles))
			return false;
		Engine engine;
		if (!engine.loadProject(temporary.path()))
			return false;
		sendKey(engine, Qt::Key_Right);
		if (!checkPosition(engine, 1, 1))
			return false;
		sendKey(engine, Qt::Key_Left);
		if (!checkPosition(engine, 0, 1))
			return false;
	}
	{
		QTemporaryDir temporary;
		QVector<QByteArray> tiles;
		for (int i = 0; i < 9; ++i)
			tiles.append(encodedTile(true, 0xF));
		tiles[4] = encodedTile(true, 0x2);
		tiles[5] = encodedTile(true, 0x2);
		if (!temporary.isValid() || !writeCollisionProject(temporary.path(), tiles))
			return false;
		Engine engine;
		if (!engine.loadProject(temporary.path()))
			return false;
		sendKey(engine, Qt::Key_Right);
		if (!checkPosition(engine, 1, 1))
			return false;
	}
	{
		QTemporaryDir temporary;
		QVector<QByteArray> tiles;
		for (int i = 0; i < 9; ++i)
			tiles.append(encodedTile(true, 0xF));
		tiles[4] = encodedTile(true, 0x2);
		tiles[5] = encodedTile(true, 0x8);
		if (!temporary.isValid() || !writeCollisionProject(temporary.path(), tiles))
			return false;
		Engine engine;
		if (!engine.loadProject(temporary.path()))
			return false;
		sendKey(engine, Qt::Key_Right);
		if (!checkPosition(engine, 2, 1))
			return false;
		sendKey(engine, Qt::Key_Left);
		if (!checkPosition(engine, 1, 1))
			return false;
	}
	return true;
}

static bool checkInvalidProjects(const QString &dataPath)
{
	Engine missing;
	if (missing.loadProject(dataPath + QStringLiteral("/does-not-exist")) || missing.errorString().isEmpty())
	{
		qCritical() << "Missing project was not rejected";
		return false;
	}
	QTemporaryDir temporary;
	if (!temporary.isValid() || !QDir().mkpath(temporary.path() + QStringLiteral("/maps")))
		return false;
	const QString mapName = temporary.path() + QStringLiteral("/maps/bad.xml");
	if (!writeFile(mapName, QByteArray("<openrpgmaker-map name=\"Bad\" width=\"1\" height=\"1\"><layer name=\"Main\">bad</layer></openrpgmaker-map>")))
		return false;
	Engine malformed;
	if (malformed.loadProject(temporary.path()) || malformed.errorString().isEmpty())
	{
		qCritical() << "Malformed map was not rejected";
		return false;
	}
	return true;
}

int main(int argc, char **argv)
{
	QApplication application(argc, argv);
	const QString dataPath = qEnvironmentVariable("OPENRPGMAKER_TEST_DATA");
	if (dataPath.isEmpty())
		return 2;
	if (!checkValidProject(dataPath) || !checkInvalidProjects(dataPath) || !checkCollisions())
		return 1;
	qInfo() << "Engine tests passed";
	return 0;
}
