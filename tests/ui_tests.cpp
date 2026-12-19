#include <QApplication>
#include <QDir>
#include <QMenuBar>
#include <QTemporaryDir>
#include "createproject.h"
#include "database.h"
#include "mainwindow.h"
#include "openproject.h"
#include "projectdata.h"

static bool smokeWidget(QWidget &widget)
{
	qInfo() << "Showing" << widget.metaObject()->className();
	widget.show();
	QApplication::processEvents();
	if (!widget.isVisible() || widget.grab().isNull())
	{
		qCritical() << "Widget smoke test failed" << widget.metaObject()->className();
		return false;
	}
	qInfo() << "Closing" << widget.metaObject()->className();
	widget.close();
	QApplication::processEvents();
	qInfo() << "Closed" << widget.metaObject()->className();
	return true;
}

int main(int argc, char **argv)
{
	QApplication application(argc, argv);
	const QString root = qEnvironmentVariable("OPENRPGMAKER_TEST_ROOT");
	if (root.isEmpty())
		return 2;
	QTemporaryDir temporary;
	if (!temporary.isValid())
		return 2;
	ProjectData::datadir = root + QStringLiteral("/data");
	ProjectData::homePath = temporary.path();
	ProjectData::projectsdir = temporary.path() + QStringLiteral("/Projects");
	if (!QDir().mkpath(ProjectData::projectsdir))
		return 2;
	qInfo() << "Testing main window";
	{
		MainWindow window;
		ProjectData::mainwindow = &window;
		if (!smokeWidget(window) || window.menuBar()->actions().isEmpty()
			|| window.aNewProject == nullptr || window.aDatabase == nullptr)
			return 1;
	}
	ProjectData::mainwindow = nullptr;
	ProjectData::resizeNumberVariables(100);
	ProjectData::resizeStringVariables(100);
	ProjectData::resizeSwitchVariables(100);
	qInfo() << "Testing database";
	{
		Database dialog;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "Testing create project";
	{
		CreateProject dialog;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "Testing open project";
	{
		OpenProject dialog;
		if (!smokeWidget(dialog))
			return 1;
	}
	qInfo() << "UI smoke tests passed";
	return 0;
}
