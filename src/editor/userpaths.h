/****************************************************************************
 *  Open RPG Maker is free software: you can redistribute it and/or modify  *
 *  it under the terms of the GNU General Public License as published by    *
 *  the Free Software Foundation, either version 2 of the License, or       *
 *  (at your option) any later version.                                     *
 *                                                                          *
 *  Open RPG Maker is distributed in the hope that it will be useful,       *
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of          *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the           *
 *  GNU General Public License for more details.                            *
 *                                                                          *
 *  You should have received a copy of the GNU General Public License      *
 *  along with Open RPG Maker. If not, see <http://www.gnu.org/licenses/>.  *
 ****************************************************************************/

#ifndef USERPATHS_H
#define USERPATHS_H

#include <QDir>
#include <QFileInfo>
#include <QString>

// Helpers for the paths saved in the settings (config.xml) and in the recovery files.
// Open RPG Maker 2K3 renamed the user data folder from ".OpenRPGMaker" to ".OpenRPGMaker2K3"
// (the folder is moved at startup). The paths saved before the move still point into the old
// folder, so they have to be mapped to the new one.
namespace UserPaths
{
	inline QString migratePath(QString path)
	{
		if (path.isEmpty())
			return path;
		path = QDir::fromNativeSeparators(path);
		path.replace("/.OpenRPGMaker/", "/.OpenRPGMaker2K3/");
		if (path.endsWith("/.OpenRPGMaker"))
			path += "2K3";
		return path;
	}

	inline QString defaultProjectsDir()
	{
		return QDir::homePath() + "/.OpenRPGMaker2K3/Projects";
	}

	// Returns a valid "projects folder" (the folder that contains the project folders):
	// - paths pointing into the old user data folder are mapped to the new one;
	// - if the folder of a project was chosen instead (it contains projectdata.xml), its parent is used;
	// - if the folder does not exist, the default projects folder is used.
	inline QString projectsDir(QString dir)
	{
		dir = migratePath(dir);
		while (dir.length() > 1 && dir.endsWith('/'))
			dir.chop(1);
		if (dir.isEmpty() || !QDir(dir).exists())
		{
			dir = defaultProjectsDir();
			QDir().mkpath(dir);
			return dir;
		}
		if (QFileInfo(dir + "/projectdata.xml").exists())
			dir = QFileInfo(dir).absolutePath();
		return dir;
	}
}

#endif // USERPATHS_H
