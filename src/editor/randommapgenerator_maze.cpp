/****************************************************************************
 *  Open RPG Maker is free software: you can redistribute it and/or modify  *
 *  it under the terms of the GNU General Public License as published by    *
 *  the Free Software Foundation, either version 3 of the License, or       *
 *  (at your option) any later version.                                     *
 *                                                                          *
 *  Open RPG Maker is distributed in the hope that it will be useful,       *
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of          *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the           *
 *  GNU General Public License for more details.                            *
 *                                                                          *
 *  You should have received a copy of the GNU General Public License       *
 *  along with Open RPG Maker. If not, see <http://www.gnu.org/licenses/>.  *
 *                                                                          *
 *  ---                                                                     *
 *  Copyright (C) 2010, Justin Davis <tuxdavis@gmail.com>                   *
 ****************************************************************************/

#include <cstdio>
#include <cstdlib>
#include "projectdata.h"
#include "projectdata_map.h"
#include "projectdata_tileset.h"
#include "projectdata_tile.h"
#include "randommapgenerator_maze.h"
#include "randomnumbergenerator.h"
#include "tilebutton.h"
#include "tilechooser.h"
#include "xmlParser.h"
#include <QVector>
#include "xmlsafe.h"

RandomMapGenerator_Maze::RandomMapGenerator_Maze(QWidget *parent) : QDialog(parent)
{
	setupUi(this);
	leName->setText("Untitled");
	configured = false;
	mapData = NULL;
	bWidthSpinButton->setSpinBox(sbWidth);
	bHeightSpinButton->setSpinBox(sbHeight);
	resize(sizeHint());
	setMinimumWidth(width());
	setMaximumWidth(width());
	setMinimumHeight(height());
	setMaximumHeight(height());
}

RandomMapGenerator_Maze::~RandomMapGenerator_Maze()
{
	if (mapData != NULL)
	{
		delete[] mapData;
		mapData = NULL;
	}
}

void RandomMapGenerator_Maze::setupGenerator(XMLNode ConfigurationNode)
{
	sbWidth->setValue(atoi(safeAttribute(ConfigurationNode, "width")));
	sbHeight->setValue(atoi(safeAttribute(ConfigurationNode, "height")));
	sldrPathStructure->setValue(atoi(safeAttribute(ConfigurationNode, "pathStructure")));
	tbWallTile->setTile(QString(safeAttribute(ConfigurationNode, "wallTile")).toUShort(0, 16));
	tbFloorTile->setTile(QString(safeAttribute(ConfigurationNode, "floorTile")).toUShort(0, 16));
}

XMLNode RandomMapGenerator_Maze::getConfigurationNode()
{
	XMLNode ConfigurationNode = XMLNode::createXMLTopNode("mazegenerator");
	ConfigurationNode.addAttribute("width", sbWidth->cleanText().toUtf8().data());
	ConfigurationNode.addAttribute("height", sbHeight->cleanText().toUtf8().data());
	ConfigurationNode.addAttribute("pathStructure", QString::number(sldrPathStructure->value()).toUtf8().data());
	ConfigurationNode.addAttribute("wallTile", QString("%1").arg(tbWallTile->getTile(), 4, 16, QChar('0')).toUtf8().data());
	ConfigurationNode.addAttribute("floorTile", QString("%1").arg(tbFloorTile->getTile(), 4, 16, QChar('0')).toUtf8().data());
	return ConfigurationNode;
}

bool RandomMapGenerator_Maze::isConfigured()
{
	return configured;
}

QStringList RandomMapGenerator_Maze::getGeneratedMapNames()
{
	return QStringList() << leName->text();
}

Map *RandomMapGenerator_Maze::getGeneratedMap(int mapNum)
{
	Q_UNUSED(mapNum);
	ProjectData::DataReference<Tileset> *tilesetRef;
	Map::TileData wallTile, floorTile;
	Tile *pTile;
	unsigned short tile = tbWallTile->getTile();
	wallTile.tilesetID = (unsigned char)((tile >> 8u) % 256);
	wallTile.tileID = (unsigned char)(tile % 256);
	wallTile.tileFlags = 0xff;
	tilesetRef = new ProjectData::DataReference<Tileset>((tile >> 8u) % 256, __FILE__, __LINE__);
	pTile = (*tilesetRef)->getTile(tile % 256);
	for (int i = 0; i < NUM_PHASES; ++i)
	{
		wallTile.phaseDirections[i] = pTile->getPhaseDirections(i);
		wallTile.phasePassability[i] = pTile->getPhasePassability(i);
	}
	delete tilesetRef;
	tile = tbFloorTile->getTile();
	floorTile.tilesetID = (unsigned char)((tile >> 8u) % 256);
	floorTile.tileID = (unsigned char)(tile % 256);
	floorTile.tileFlags = 0xff;
	tilesetRef = new ProjectData::DataReference<Tileset>((tile >> 8u) % 256, __FILE__, __LINE__);
	for (int i = 0; i < NUM_PHASES; ++i)
	{
		floorTile.phaseDirections[i] = pTile->getPhaseDirections(i);
		floorTile.phasePassability[i] = pTile->getPhasePassability(i);
	}
	delete tilesetRef;
	if (mapData != NULL)
	{
		Map *generatedMap = new Map;
		generatedMap->setName(leName->text());
		generatedMap->resizeMap(mapWidth, mapHeight);
		generatedMap->setBorderTile(tbWallTile->getTile());
		for (int y = 0; y < mapHeight; ++y)
		{
			for (int x = 0; x < mapWidth; ++x)
			{
				if (mapData[y * mapWidth + x] == CELL_WALL)
					generatedMap->setTileData(x, y, 0, wallTile);
				else if (mapData[y * mapWidth + x] == CELL_FLOOR)
					generatedMap->setTileData(x, y, 0, floorTile);
				else
					generatedMap->setTileData(x, y, 0, wallTile);
			}
		}
		generatedMap->autoCalcAllTileFlags(0);
		return generatedMap;
	}
	return NULL;
}

void RandomMapGenerator_Maze::generateMaze(unsigned long seed)
{
	Loading *generatingIndicator;
	int pathType, startX, startY;
	generatingIndicator = new Loading("Generating Maze");
	generatingIndicator->show();
	numberGenerator.seedGenerator(seed);
	srand(seed);
	mapWidth = sbWidth->value();
	mapHeight = sbHeight->value();
	if (mapData != NULL)
	{
		delete[] mapData;
		mapData = NULL;
	}
	mapData = new int[mapWidth * mapHeight];
	for (int y = 0; y < mapHeight; ++y)
	{
		for (int x = 0; x < mapWidth; ++x)
		{
			if (x == 0 || x == mapWidth - 1 || y == 0 || y == mapHeight - 1)
				mapData[y * mapWidth + x] = CELL_WALL;
			else
				mapData[y * mapWidth + x] = CELL_UNVISITED;
		}
	}
	pathStructure = sldrPathStructure->value();
	pathType = (int)numberGenerator.getRandomNumber(1ul, 20ul) % 4;
	if (pathType == PATH_TOPTOBOTTOM)
	{
		int x, y;
		bool done = false;
		startX = (int)numberGenerator.getRandomNumber(1ul, (unsigned long)(mapWidth - 2));
		startY = 1;
		generateMaze(startX, startY);
		while (!done)
		{
			bool found1 = false;
			for (y = 0; y < mapHeight; ++y)
			{
				for (x = 0; x < mapWidth; ++x)
				{
					if (mapData[y * mapWidth + x] == CELL_UNVISITED)
					{
						fixMaze(x, y);
						found1 = true;
					}
				}
			}
			if (!found1)
				done = true;
		}
	}
	else if (pathType == PATH_BOTTOMTOTOP)
	{
		int x, y;
		bool done = false;
		startX = (int)numberGenerator.getRandomNumber(1ul, (unsigned long)(mapWidth - 2));
		startY = mapHeight - 2;
		generateMaze(startX, startY);
		while (!done)
		{
			bool found1 = false;
			for (y = 0; y < mapHeight; ++y)
			{
				for (x = 0; x < mapWidth; ++x)
				{
					if (mapData[y * mapWidth + x] == CELL_UNVISITED)
					{
						fixMaze(x, y);
						found1 = true;
					}
				}
			}
			if (!found1)
				done = true;
		}
	}
	else if (pathType == PATH_LEFTTORIGHT)
	{
		int x, y;
		bool done = false;
		startX = 1;
		startY = (int)numberGenerator.getRandomNumber(1ul, (unsigned long)(mapHeight - 2));
		generateMaze(startX, startY);
		while (!done)
		{
			bool found1 = false;
			for (y = 0; y < mapHeight; ++y)
			{
				for (x = 0; x < mapWidth; ++x)
				{
					if (mapData[y * mapWidth + x] == CELL_UNVISITED)
					{
						fixMaze(x, y);
						found1 = true;
					}
				}
			}
			if (!found1)
				done = true;
		}
	}
	else if (pathType == PATH_RIGHTTOLEFT)
	{
		int x, y;
		bool done = false;
		startX = mapWidth - 2;
		startY = (int)numberGenerator.getRandomNumber(1ul, (unsigned long)(mapHeight - 2));
		generateMaze(startX, startY);
		while (!done)
		{
			bool found1 = false;
			for (y = 0; y < mapHeight; ++y)
			{
				for (x = 0; x < mapWidth; ++x)
				{
					if (mapData[y * mapWidth + x] == CELL_UNVISITED)
					{
						fixMaze(x, y);
						found1 = true;
					}
				}
			}
			if (!found1)
				done = true;
		}
	}
	generatingIndicator->doneLoading();
	delete generatingIndicator;
}

void RandomMapGenerator_Maze::on_buttonBox_helpRequested()
{
	ProjectData::helpManual->loadIndex("Maze Generator");
	if (!ProjectData::helpManual->isVisible())
		ProjectData::helpManual->show();
	else
		ProjectData::helpManual->raise();
	ProjectData::helpManual->activateWindow();
}

void RandomMapGenerator_Maze::on_buttonBox_accepted()
{
	configured = true;
}

int RandomMapGenerator_Maze::numNeighbors(int x, int y)
{
	int x2, y2, numneighbors = 0;
	x2 = x;
	y2 = y - 1;
	if (x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_FLOOR)
			++numneighbors;
	}
	x2 = x - 1;
	y2 = y;
	if (x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_FLOOR)
			++numneighbors;
	}
	x2 = x + 1;
	y2 = y;
	if (x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_FLOOR)
			++numneighbors;
	}
	x2 = x;
	y2 = y + 1;
	if (x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_FLOOR)
			++numneighbors;
	}
	return numneighbors;
}

void RandomMapGenerator_Maze::generateMaze(int x, int y, int direction)
{
	// Iterative version of the original recursive function. The recursion depth was proportional to the
	// number of cells, which overflowed the stack (1 MB on Windows) and made the application crash. The
	// operations and the random numbers are used in the same order as before, so a given seed still
	// gives the same maze.
	struct Frame
	{
		int x, y, direction, step;
		bool north, south, east, west;
		int northPriority, southPriority, eastPriority, westPriority, next;
	};
	QVector<Frame> stack;
	int callX = x;
	int callY = y;
	int callDirection = direction;
	for (;;)
	{
		// "Call" generateMaze(callX, callY, callDirection)
		int x2, y2;
		QCoreApplication::processEvents();
		if (mapData[callY * mapWidth + callX] == CELL_UNVISITED)
		{
			mapData[callY * mapWidth + callX] = CELL_FLOOR;
			const int offsetX[4] = {0, 0, 1, -1};
			const int offsetY[4] = {-1, 1, 0, 0};
			for (int d = 0; d < 4; ++d)
			{
				x2 = callX + offsetX[d];
				y2 = callY + offsetY[d];
				if (x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
				{
					if (numNeighbors(x2, y2) > 1 && mapData[y2 * mapWidth + x2] == CELL_UNVISITED)
						mapData[y2 * mapWidth + x2] = CELL_WALL;
				}
			}
			Frame frame;
			frame.x = callX;
			frame.y = callY;
			frame.direction = callDirection;
			frame.step = 0;
			stack.append(frame);
		}
		// Run the frame on top of the stack until it makes a new call or ends
		bool called = false;
		while (!stack.isEmpty() && !called)
		{
			Frame &f = stack.last();
			if (f.step == 0)
			{
				int max = 0;
				f.northPriority = 50;
				f.southPriority = 50;
				f.eastPriority = 50;
				f.westPriority = 50;
				if (f.direction == DIR_NORTH)
				{
					f.northPriority += pathStructure;
					f.eastPriority -= pathStructure;
					f.westPriority -= pathStructure;
				}
				else if (f.direction == DIR_SOUTH)
				{
					f.southPriority += pathStructure;
					f.eastPriority -= pathStructure;
					f.westPriority -= pathStructure;
				}
				else if (f.direction == DIR_EAST)
				{
					f.eastPriority += pathStructure;
					f.northPriority -= pathStructure;
					f.southPriority -= pathStructure;
				}
				else if (f.direction == DIR_WEST)
				{
					f.westPriority += pathStructure;
					f.northPriority -= pathStructure;
					f.southPriority -= pathStructure;
				}
				x2 = f.x;
				y2 = f.y - 1;
				f.north = !(x2 <= 0 || x2 >= mapWidth - 1 || y2 <= 0 || y2 >= mapHeight - 1) && mapData[y2 * mapWidth + x2] == CELL_UNVISITED;
				x2 = f.x;
				y2 = f.y + 1;
				f.south = !(x2 <= 0 || x2 >= mapWidth - 1 || y2 <= 0 || y2 >= mapHeight - 1) && mapData[y2 * mapWidth + x2] == CELL_UNVISITED;
				x2 = f.x + 1;
				y2 = f.y;
				f.east = !(x2 <= 0 || x2 >= mapWidth - 1 || y2 <= 0 || y2 >= mapHeight - 1) && mapData[y2 * mapWidth + x2] == CELL_UNVISITED;
				x2 = f.x - 1;
				y2 = f.y;
				f.west = !(x2 <= 0 || x2 >= mapWidth - 1 || y2 <= 0 || y2 >= mapHeight - 1) && mapData[y2 * mapWidth + x2] == CELL_UNVISITED;
				if (f.north)
					max += f.northPriority;
				if (f.south)
					max += f.southPriority;
				if (f.east)
					max += f.eastPriority;
				if (f.west)
					max += f.westPriority;
				if (max > 0)
				{
					f.next = numberGenerator.getRandomNumber(1, max);
					f.step = 1;
				}
				else
				{
					// Nothing left to explore from this cell: back to the previous one
					stack.removeLast();
					continue;
				}
			}
			while (f.step <= 4 && !called)
			{
				if (f.step == 1 && f.north)
				{
					f.next -= f.northPriority;
					if (f.next <= 0)
					{
						called = true;
						callX = f.x;
						callY = f.y - 1;
						callDirection = DIR_NORTH;
					}
				}
				else if (f.step == 2 && f.south)
				{
					f.next -= f.southPriority;
					if (f.next <= 0)
					{
						called = true;
						callX = f.x;
						callY = f.y + 1;
						callDirection = DIR_SOUTH;
					}
				}
				else if (f.step == 3 && f.east)
				{
					f.next -= f.eastPriority;
					if (f.next <= 0)
					{
						called = true;
						callX = f.x + 1;
						callY = f.y;
						callDirection = DIR_EAST;
					}
				}
				else if (f.step == 4 && f.west)
				{
					f.next -= f.westPriority;
					if (f.next <= 0)
					{
						called = true;
						callX = f.x - 1;
						callY = f.y;
						callDirection = DIR_WEST;
					}
				}
				++f.step;
			}
			if (!called && f.step > 4)
				f.step = 0;
		}
		if (!called)
			break;
	}
}

bool RandomMapGenerator_Maze::fixMaze(int x, int y)
{
	int x2, y2;
	bool opened = false;
	QCoreApplication::processEvents();
	x2 = x;
	y2 = y - 1;
	if (!opened && x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_WALL)
		{
			int numneighbors = numNeighbors(x2, y2);
			if (numneighbors >= 1)
			{
				mapData[y2 * mapWidth + x2] = CELL_FLOOR;
				opened = true;
				generateMaze(x, y);
			}
		}
	}
	x2 = x - 1;
	y2 = y;
	if (!opened && x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_WALL)
		{
			int numneighbors = numNeighbors(x2, y2);
			if (numneighbors >= 1)
			{
				mapData[y2 * mapWidth + x2] = CELL_FLOOR;
				opened = true;
				generateMaze(x, y);
			}
		}
	}
	x2 = x + 1;
	y2 = y;
	if (!opened && x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_WALL)
		{
			int numneighbors = numNeighbors(x2, y2);
			if (numneighbors >= 1)
			{
				mapData[y2 * mapWidth + x2] = CELL_FLOOR;
				opened = true;
				generateMaze(x, y);
			}
		}
	}
	x2 = x;
	y2 = y + 1;
	if (!opened && x2 > 0 && x2 < mapWidth - 1 && y2 > 0 && y2 < mapHeight - 1)
	{
		if (mapData[y2 * mapWidth + x2] == CELL_WALL)
		{
			int numneighbors = numNeighbors(x2, y2);
			if (numneighbors >= 1)
			{
				mapData[y2 * mapWidth + x2] = CELL_FLOOR;
				opened = true;
				generateMaze(x, y);
			}
		}
	}
	return opened;
}
