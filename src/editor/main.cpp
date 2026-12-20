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

#include <QDir>
#include <QRect>
#include <QSplashScreen>
#include <QBitmap>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "audiomanager.h"
#include "clipboard.h"
#include "helpmanual.h"
#include "localization.h"
#include "mainwindow.h"
#include "projectdata.h"
#include "xmlParser.h"

int main(int argc, char *argv[])
{
	QApplication app(argc, argv);
	Localization::install(app);
	QPixmap pixmap = QPixmap(":/images/splashScreen.png");
	QSplashScreen splashScreen(pixmap);
	QDir homeDir = QDir::home();
	int returnValue;
	splashScreen.setMask(pixmap.mask());
	splashScreen.show();
	app.processEvents();
	// The user data folder was called ".OpenRPGMaker" before the project became "Open RPG Maker 2K3":
	// move it to its new name so that existing projects and settings are kept.
	if (!homeDir.exists(".OpenRPGMaker2K3") && homeDir.exists(".OpenRPGMaker"))
	{
		if (homeDir.rename(".OpenRPGMaker", ".OpenRPGMaker2K3"))
			printf("Moved the user data folder .OpenRPGMaker to .OpenRPGMaker2K3\n");
		else
			printf("Warning: could not move the user data folder .OpenRPGMaker to .OpenRPGMaker2K3\n");
	}
	if (!homeDir.exists(".OpenRPGMaker2K3"))
		homeDir.mkdir(".OpenRPGMaker2K3");
	homeDir.cd(".OpenRPGMaker2K3");
	homeDir.mkdir("Projects");
	app.processEvents();
	ProjectData::setupProjectData();
	app.processEvents();
	sscanf(VERSION, "%d.%d.%d", &ProjectData::majorVersion, &ProjectData::minorVersion, &ProjectData::develVersion);
	printf("Open RPG Maker 2K3 v%d.%d.%d\n", ProjectData::majorVersion, ProjectData::minorVersion, ProjectData::develVersion);
	printf("Using file format version: %d\n", FILE_FORMAT_VERSION);
	ProjectData::mainwindow = new MainWindow;
	app.processEvents();
	ProjectData::mainwindow->setupWindow(argc, argv);
	app.processEvents();
	ProjectData::mainwindow->show();
	app.processEvents();
	srand(ProjectData::randomSeed);
	splashScreen.finish(ProjectData::mainwindow);
	returnValue = app.exec();
	return returnValue;
}
