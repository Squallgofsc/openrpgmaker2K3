#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QStandardPaths>
#include "gamedisk.h"

namespace
{
	bool copyFile(const QString &source, const QString &destination, QString &error)
	{
		if (QFile::exists(destination))
		{
			error = QCoreApplication::translate("GameDisk", "Destination file already exists: \"%1\".").arg(destination);
			return false;
		}
		if (!QFile::copy(source, destination))
		{
			error = QCoreApplication::translate("GameDisk", "Failed to copy \"%1\" to \"%2\".").arg(source, destination);
			return false;
		}
		return true;
	}

	bool copyDirectory(const QString &source, const QString &destination, QString &error)
	{
		QDir sourceDirectory(source);
		if (!sourceDirectory.exists())
		{
			error = QCoreApplication::translate("GameDisk", "Source directory does not exist: \"%1\".").arg(source);
			return false;
		}
		if (!QDir().mkpath(destination))
		{
			error = QCoreApplication::translate("GameDisk", "Failed to create directory: \"%1\".").arg(destination);
			return false;
		}
		QDirIterator iterator(source, QDir::Files|QDir::Dirs|QDir::Hidden|QDir::NoDotAndDotDot|QDir::NoSymLinks, QDirIterator::Subdirectories);
		while (iterator.hasNext())
		{
			iterator.next();
			const QString relativePath = sourceDirectory.relativeFilePath(iterator.filePath());
			const QString targetPath = QDir(destination).absoluteFilePath(relativePath);
			if (iterator.fileInfo().isDir())
			{
				if (!QDir().mkpath(targetPath))
				{
					error = QCoreApplication::translate("GameDisk", "Failed to create directory: \"%1\".").arg(targetPath);
					return false;
				}
			}
			else if (!copyFile(iterator.filePath(), targetPath, error))
				return false;
		}
		return true;
	}

	bool writeTextFile(const QString &fileName, const QString &text, QString &error)
	{
		QFile file(fileName);
		if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
		{
			error = QCoreApplication::translate("GameDisk", "Failed to write \"%1\".").arg(fileName);
			return false;
		}
		file.write(text.toUtf8());
		return true;
	}
}

bool GameDisk::create(const QString &projectPath, const QString &destination, QString &error)
{
	error.clear();
	const QString sourceProject = QDir(projectPath).absolutePath();
	const QString target = QDir(destination).absolutePath();
	if (sourceProject == target || target.startsWith(sourceProject + "/"))
	{
		error = QCoreApplication::translate("GameDisk", "The destination must be outside the project directory.");
		return false;
	}
	QDir targetDirectory(target);
	if (targetDirectory.exists() && !targetDirectory.entryList(QDir::Files|QDir::Dirs|QDir::Hidden|QDir::NoDotAndDotDot|QDir::NoSymLinks).isEmpty())
	{
		error = QCoreApplication::translate("GameDisk", "The destination directory is not empty: \"%1\".").arg(target);
		return false;
	}
	if (!QDir(sourceProject + "/maps").exists())
	{
		error = QCoreApplication::translate("GameDisk", "The project has no maps directory: \"%1\".").arg(sourceProject);
		return false;
	}
#ifdef Q_OS_WIN
	const QString engineName = "OpenRPGMaker2K3Engine.exe";
#else
	const QString engineName = "OpenRPGMaker2K3Engine";
#endif
	const QString engineSource = QCoreApplication::applicationDirPath() + "/" + engineName;
	if (!QFileInfo::exists(engineSource))
	{
		error = QCoreApplication::translate("GameDisk", "The game engine was not found: \"%1\". Build the project first.").arg(engineSource);
		return false;
	}
	QString dataSource = QCoreApplication::applicationDirPath() + "/data";
	if (!QDir(dataSource).exists())
		dataSource = QDir::current().absolutePath() + "/data";
	if (!QDir(dataSource).exists())
	{
		error = QCoreApplication::translate("GameDisk", "The global data directory was not found: \"%1\".").arg(dataSource);
		return false;
	}
	if (!QDir().mkpath(target) || !copyDirectory(sourceProject, target + "/project", error)
		|| !copyFile(engineSource, target + "/" + engineName, error)
		|| !copyDirectory(dataSource, target + "/data", error))
		return false;
#ifndef Q_OS_WIN
	QFile::setPermissions(target + "/" + engineName, QFile::ReadOwner|QFile::WriteOwner|QFile::ExeOwner|QFile::ReadGroup|QFile::ExeGroup|QFile::ReadOther|QFile::ExeOther);
#endif
	if (!writeTextFile(target + "/run.sh", "#!/bin/sh\ncd \"$(dirname \"$0\")\"\nexec ./OpenRPGMaker2K3Engine \"$PWD/project\"\n", error)
		|| !writeTextFile(target + "/run.bat", "@echo off\r\ncd /d \"%~dp0\"\r\nOpenRPGMaker2K3Engine.exe \"%~dp0project\"\r\n", error))
		return false;
#ifndef Q_OS_WIN
	QFile::setPermissions(target + "/run.sh", QFile::ReadOwner|QFile::WriteOwner|QFile::ExeOwner|QFile::ReadGroup|QFile::ExeGroup|QFile::ReadOther|QFile::ExeOther);
#endif
	const QString readme = "Open RPG Maker 2K3 - Game Disk\n\n"
		"Lancer le jeu / Run the game:\n"
		"- Linux/macOS : ./run.sh\n"
		"- Windows : run.bat\n\n"
		"Commandes / Controls : fleches pour se deplacer, Tab pour changer de carte, Echap pour quitter.\n"
		"Arrow keys move, Tab switches maps, Escape quits.\n\n"
		"Linux et macOS necessitent le runtime Qt6. Sous Windows, windeployqt6 est utilise pour deployer le runtime Qt.\n"
		"Linux and macOS require the Qt6 runtime. Windows uses windeployqt6 to deploy the Qt runtime.\n";
	if (!writeTextFile(target + "/README.txt", readme, error))
		return false;
#ifdef Q_OS_WIN
	QString deployTool = QStandardPaths::findExecutable("windeployqt6");
	if (deployTool.isEmpty())
		deployTool = QStandardPaths::findExecutable("windeployqt");
	if (deployTool.isEmpty())
	{
		error = QCoreApplication::translate("GameDisk", "windeployqt6 was not found. Install the Qt6 tools or run windeployqt manually in the destination directory.");
		return false;
	}
	QProcess process;
	const int result = process.execute(deployTool, QStringList() << "--dir" << target << target + "/" + engineName);
	if (result != 0)
	{
		error = QCoreApplication::translate("GameDisk", "windeployqt failed with exit code %1.").arg(result);
		return false;
	}
#endif
	return true;
}
