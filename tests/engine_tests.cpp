#include <QApplication>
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
	if (!checkValidProject(dataPath) || !checkInvalidProjects(dataPath))
		return 1;
	qInfo() << "Engine tests passed";
	return 0;
}
