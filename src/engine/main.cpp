#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QMessageBox>
#include <QTextStream>
#include "localization.h"
#include "engine.h"

int main(int argc, char *argv[])
{
	QApplication application(argc, argv);
	Localization::install(application);
	const QStringList arguments = application.arguments();
	const bool checkOnly = arguments.contains("--check");
	QString projectPath = QDir::currentPath();
	const QString bundledProject = QCoreApplication::applicationDirPath() + "/project";
	if (QDir(bundledProject).exists())
		projectPath = bundledProject;
	for (int i = 1; i < arguments.size(); ++i)
	{
		if (arguments[i] != "--check")
		{
			projectPath = arguments[i];
			break;
		}
	}
	Engine engine;
	if (!engine.loadProject(projectPath))
	{
		if (checkOnly)
			QTextStream(stderr) << engine.errorString() << Qt::endl;
		else
			QMessageBox::critical(nullptr, QCoreApplication::translate("Engine", "Open RPG Maker 2K3 Engine"), engine.errorString());
		return 1;
	}
	if (checkOnly)
		return 0;
	engine.show();
	return application.exec();
}
