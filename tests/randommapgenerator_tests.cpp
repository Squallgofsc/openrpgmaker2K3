#include <QApplication>
#include <QDir>
#include <QString>
#include <cstdlib>
#include "projectdata.h"
#include "randommapgenerator_worldmap.h"
#include "randommapgenerator_cavernstructure.h"
#include "randommapgenerator_dungeonstructure.h"
#include "randommapgenerator_maze.h"

static XMLNode worldConfiguration(const QString &size)
{
	XMLNode configuration = XMLNode::createXMLTopNode("worldmapgenerator");
	configuration.addAttribute("mapSize", size.toUtf8().constData());
	configuration.addAttribute("waterTile", "0000");
	configuration.addAttribute("blankTile", "0000");
	for (int i = 0; i < 5; ++i)
	{
		XMLNode continent = configuration.addChild("continent");
		continent.addAttribute("tile", QString("%1").arg(i * 6 + 1, 4, 16, QChar('0')).toUtf8().constData());
		continent.addAttribute("amount", "lots");
		continent.addAttribute("size", "large");
		for (int j = 0; j < 6; ++j)
		{
			XMLNode terrain = continent.addChild("terrain");
			terrain.addAttribute("tile", QString("%1").arg(i * 6 + j + 1, 4, 16, QChar('0')).toUtf8().constData());
			terrain.addAttribute("amount", "lots");
			terrain.addAttribute("size", "large");
		}
	}
	return configuration;
}

static void changeWorldTiles(RandomMapGenerator_WorldMap &generator)
{
	for (int i = 0; i < 5; ++i)
	{
		generator.sbContinentNumber->setValue(i + 1);
		generator.sbNumTerrain->setValue(6);
		generator.rbCAmount_Lots->setChecked(true);
		generator.rbCSize_Large->setChecked(true);
		generator.tbContinentTile->setTile(i * 6 + 31);
		for (int j = 0; j < 6; ++j)
		{
			generator.sbTerrainNumber->setValue(j + 1);
			generator.rbTAmount_Lots->setChecked(true);
			generator.rbTSize_Large->setChecked(true);
			generator.tbTerrainTile->setTile(i * 6 + j + 31);
		}
	}
}

static QString worldSize(const QString &mode)
{
	if (mode.contains("medium"))
		return QStringLiteral("medium");
	if (mode.contains("large") && !mode.contains("extralarge") && !mode.contains("huge"))
		return QStringLiteral("large");
	if (mode.contains("extralarge"))
		return QStringLiteral("extralarge");
	if (mode.contains("huge"))
		return QStringLiteral("huge");
	return QStringLiteral("small");
}

int main(int argc, char **argv)
{
	QApplication application(argc, argv);
	if (argc < 2)
		return 2;
	const QString mode = QString::fromLocal8Bit(argv[1]);
	const unsigned long seed = argc > 2 ? std::strtoul(argv[2], nullptr, 10) : 123456789ul;
	const QString dataPath = qEnvironmentVariable("OPENRPGMAKER_TEST_DATA");
	const QString homePath = qEnvironmentVariable("OPENRPGMAKER_TEST_HOME");
	if (dataPath.isEmpty() || homePath.isEmpty())
		return 2;
	ProjectData::homePath = homePath;
	ProjectData::projectLocation = dataPath;
	if (!QDir().mkpath(homePath + QStringLiteral("/storage")) || !ProjectData::loadTilesets())
		return 2;
	if (mode.startsWith(QStringLiteral("world")))
	{
		RandomMapGenerator_WorldMap generator;
		generator.setupGenerator(worldConfiguration(worldSize(mode)));
		changeWorldTiles(generator);
		if (mode == QStringLiteral("world-invalid"))
		{
			generator.tbContinentTile->setTile(255);
			generator.tbTerrainTile->setTile(255);
		}
		generator.generateWorldMap(seed);
		if (mode.endsWith(QStringLiteral("-repeat")))
			generator.generateWorldMap(seed + 1);
	}
	else if (mode.startsWith(QStringLiteral("cavern")))
	{
		RandomMapGenerator_CavernStructure generator;
		generator.sbWidth->setValue(512);
		generator.sbHeight->setValue(512);
		generator.cbSurroundWithWall->setChecked(true);
		generator.cbUseLowerWall->setChecked(true);
		generator.cbUseUpperWall->setChecked(true);
		generator.cbUseFloorB->setChecked(true);
		generator.cbUseFloorC->setChecked(true);
		if (mode == QStringLiteral("cavern-below"))
			generator.rbWallBelowFloor->setChecked(true);
		else
			generator.rbWallAboveFloor->setChecked(true);
		generator.generateCavernStructure(seed);
	}
	else if (mode.startsWith(QStringLiteral("dungeon")))
	{
		RandomMapGenerator_DungeonStructure generator;
		generator.sbNumRooms->setValue(100);
		generator.sbMinRoomWidth->setValue(2);
		generator.sbMinRoomHeight->setValue(2);
		generator.sbMaxRoomWidth->setValue(10);
		generator.sbMaxRoomHeight->setValue(10);
		generator.sbMinHallLength->setValue(10);
		generator.sbMaxHallLength->setValue(20);
		generator.cbRemoveDeadEnds->setChecked(true);
		generator.cbUseLowerWall->setChecked(true);
		generator.cbUseUpperWall->setChecked(true);
		generator.cbUseRoomFloorB->setChecked(true);
		generator.cbUseRoomFloorC->setChecked(true);
		generator.cbUseHallFloorB->setChecked(true);
		generator.cbUseHallFloorC->setChecked(true);
		if (mode == QStringLiteral("dungeon-below"))
			generator.rbWallBelowFloor->setChecked(true);
		else
			generator.rbWallAboveFloor->setChecked(true);
		generator.generateDungeonStructure(seed);
	}
	else if (mode.startsWith(QStringLiteral("maze")))
	{
		RandomMapGenerator_Maze generator;
		const int dimension = mode == QStringLiteral("maze-small") ? 128 : 512;
		generator.sbWidth->setValue(dimension);
		generator.sbHeight->setValue(dimension);
		generator.sldrPathStructure->setValue(25);
		generator.generateMaze(seed);
	}
	else
		return 2;
	return 0;
}
