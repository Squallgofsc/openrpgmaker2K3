#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QTranslator>
#include "localization.h"

namespace
{
	QString normalizedLanguage(const QString &language)
	{
		return language.startsWith("fr", Qt::CaseInsensitive) ? QStringLiteral("fr") : QStringLiteral("en");
	}

	QString catalogPath(const QString &language)
	{
		const QString fileName = QStringLiteral("openrpgmaker2k3_%1.qm").arg(language);
		const QStringList directories = QStringList()
			<< QCoreApplication::applicationDirPath() + "/data/translations"
			<< QDir::current().absolutePath() + "/data/translations";
		for (const QString &directory : directories)
		{
			const QString path = QDir(directory).absoluteFilePath(fileName);
			if (QFileInfo::exists(path))
				return path;
		}
		return QString();
	}

	bool applyLanguage(QApplication &application, const QString &language)
	{
		QTranslator *replacement = nullptr;
		if (language == "fr")
		{
			const QString path = catalogPath(language);
			if (path.isEmpty())
				return false;
			replacement = new QTranslator(&application);
			if (!replacement->load(path))
			{
				delete replacement;
				return false;
			}
		}
		QTranslator *previous = application.findChild<QTranslator *>(QStringLiteral("openrpgmaker-translator"));
		if (previous != nullptr)
		{
			application.removeTranslator(previous);
			delete previous;
		}
		if (replacement != nullptr)
		{
			replacement->setObjectName(QStringLiteral("openrpgmaker-translator"));
			application.installTranslator(replacement);
		}
		return true;
	}
}

QString Localization::language()
{
	const QString overrideLanguage = QString::fromLocal8Bit(qgetenv("OPENRPGMAKER_LANGUAGE"));
	if (!overrideLanguage.isEmpty())
		return normalizedLanguage(overrideLanguage);
	const QSettings settings(QStringLiteral("OpenRPGMaker2K3"), QStringLiteral("OpenRPGMaker2K3"));
	return normalizedLanguage(settings.value(QStringLiteral("language"), QStringLiteral("en")).toString());
}

void Localization::install(QApplication &application)
{
	applyLanguage(application, language());
}

bool Localization::setLanguage(QApplication &application, const QString &language)
{
	const QString normalized = normalizedLanguage(language);
	if (!applyLanguage(application, normalized))
		return false;
	QSettings settings(QStringLiteral("OpenRPGMaker2K3"), QStringLiteral("OpenRPGMaker2K3"));
	settings.setValue(QStringLiteral("language"), normalized);
	settings.sync();
	return true;
}
