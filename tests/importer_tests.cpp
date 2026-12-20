#include <QApplication>
#include <QDirIterator>
#include <QFile>
#include <QImage>
#include <QMessageBox>
#include <QTimer>
#include <QXmlStreamReader>
#include "importerplugin.h"
#include "projectdata_baseevent.h"
#include "projectdata_map.h"

class TestImporter : public ImporterPlugin
{
	public:
		using ImporterPlugin::drawImage;
		using ImporterPlugin::isImageEmpty;
		using ImporterPlugin::validateImage;
		void runImporter() override {}
		QString getImporterName() override { return QStringLiteral("Test"); }
		QString getImporterDescription() override { return QStringLiteral("Test importer"); }
};

static void closeActiveMessageBox()
{
	QMessageBox *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
	if (box != nullptr)
		box->done(QDialog::Rejected);
}

static bool checkImageValidation()
{
	TestImporter importer;
	QImage valid(480, 256, QImage::Format_ARGB32);
	valid.fill(qRgba(10, 20, 30, 255));
	if (!importer.validateImage(valid, QStringLiteral("valid.png"), QStringLiteral("Tileset"), 480, 256))
		return false;
	QTimer dialogCloser;
	QObject::connect(&dialogCloser, &QTimer::timeout, closeActiveMessageBox);
	dialogCloser.start(10);
	QImage wrongSize(10, 10, QImage::Format_ARGB32);
	wrongSize.fill(Qt::black);
	const bool wrongSizeResult = importer.validateImage(wrongSize, QStringLiteral("wrong.png"), QStringLiteral("Tileset"), 480, 256);
	const bool nullResult = importer.validateImage(QImage(), QStringLiteral("missing.png"), QStringLiteral("Tileset"), 480, 256);
	dialogCloser.stop();
	if (wrongSizeResult || nullResult)
		return false;
	if (!importer.isImageEmpty(QImage()) || !importer.isImageEmpty(valid))
		return false;
	QImage varied(2, 2, QImage::Format_ARGB32);
	varied.setPixel(0, 0, qRgba(1, 2, 3, 255));
	varied.setPixel(1, 0, qRgba(4, 5, 6, 255));
	varied.setPixel(0, 1, qRgba(7, 8, 9, 255));
	varied.setPixel(1, 1, qRgba(10, 11, 12, 255));
	if (importer.isImageEmpty(varied))
		return false;
	const QRgb transparent = qRgba(255, 0, 255, 255);
	varied.setPixel(0, 0, transparent);
	QImage destination(2, 2, QImage::Format_ARGB32);
	destination.fill(Qt::black);
	importer.drawImage(varied, QRect(0, 0, 2, 2), destination, QPoint(0, 0), transparent);
	if (destination.pixel(0, 0) != qRgba(0, 0, 0, 0) || destination.pixel(1, 0) != varied.pixel(1, 0))
		return false;
	return true;
}

static bool checkEventCopy()
{
	BaseEvent base(BaseEvent::MAPEVENT, BaseEvent::TYPE_TOPLEVELEVENT);
	BaseEvent::Event *event = BaseEvent::Event::newEvent(&base, BaseEvent::TYPE_VARIABLEMULTIVALUECONDITIONALBRANCH);
	if (event == nullptr)
		return false;
	auto *branch = dynamic_cast<BaseEvent::VariableMultiValueConditionalBranch *>(event);
	if (branch == nullptr)
	{
		delete event;
		return false;
	}
	auto *value = new BaseEvent::VariableMultiValueConditionalBranch::VariableValue;
	value->value = 42;
	value->valueStoredInVariable = true;
	branch->addValue(value);
	BaseEvent::Event *copyEvent = BaseEvent::Event::newEvent(event, &base);
	if (copyEvent == nullptr)
	{
		delete event;
		return false;
	}
	auto *copy = dynamic_cast<BaseEvent::VariableMultiValueConditionalBranch *>(copyEvent);
	const bool passed = copy != nullptr && copy->getNumValues() == 1
		&& copy->getValue(0)->value == 42 && copy->getValue(0)->valueStoredInVariable;
	delete copyEvent;
	delete event;
	return passed;
}

static bool checkMapTileRoundTrip()
{
	Map map;
	Map::TileData tile = map.getTileData(0, 0, 0);
	tile.tilesetID = 0x12;
	tile.tileID = 0x34;
	tile.tileFlags = 0x56;
	for (int phase = 0; phase < NUM_PHASES; ++phase)
	{
		tile.phaseDirections[phase] = phase % 16;
		tile.phasePassability[phase] = phase % 2 == 0;
	}
	map.setTileData(0, 0, 0, tile);
	XMLNode node = map.getMapNode();
	Map loaded(node);
	const Map::TileData loadedTile = loaded.getTileData(0, 0, 0);
	if (loadedTile.tilesetID != tile.tilesetID || loadedTile.tileID != tile.tileID
		|| loadedTile.tileFlags != tile.tileFlags)
		return false;
	for (int phase = 0; phase < NUM_PHASES; ++phase)
	{
		if (loadedTile.phaseDirections[phase] != tile.phaseDirections[phase]
			|| loadedTile.phasePassability[phase] != tile.phasePassability[phase])
		{
			qCritical() << "Map tile round-trip failed for phase" << phase;
			return false;
		}
	}
	return true;
}

static bool checkXmlData(const QString &dataPath)
{
	QDirIterator iterator(dataPath, QStringList() << QStringLiteral("*.xml"), QDir::Files, QDirIterator::Subdirectories);
	int count = 0;
	while (iterator.hasNext())
	{
		const QString fileName = iterator.next();
		QFile file(fileName);
		if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
		{
			qCritical() << "Cannot open" << fileName;
			return false;
		}
		QXmlStreamReader reader(&file);
		bool hasRoot = false;
		while (!reader.atEnd())
		{
			reader.readNext();
			if (reader.isStartElement())
				hasRoot = true;
		}
		if (reader.hasError() || !hasRoot)
		{
			qCritical() << "Invalid XML" << fileName << reader.errorString();
			return false;
		}
		++count;
	}
	if (count < 100)
	{
		qCritical() << "Too few XML files found" << count;
		return false;
	}
	qInfo() << "Validated XML files" << count;
	return true;
}

int main(int argc, char **argv)
{
	QApplication application(argc, argv);
	const QString dataPath = qEnvironmentVariable("OPENRPGMAKER_TEST_DATA");
	if (dataPath.isEmpty())
		return 2;
	if (!checkImageValidation())
	{
		qCritical() << "Image validation test failed";
		return 1;
	}
	if (!checkEventCopy())
	{
		qCritical() << "Event copy test failed";
		return 1;
	}
	if (!checkMapTileRoundTrip())
	{
		qCritical() << "Map tile round-trip test failed";
		return 1;
	}
	if (!checkXmlData(dataPath))
		return 1;
	qInfo() << "Importer and XML data tests passed";
	return 0;
}
