#ifndef LOCALIZATION_H
#define LOCALIZATION_H

class QApplication;
class QString;

class Localization
{
	public:
		static QString language();
		static void install(QApplication &application);
		static bool setLanguage(QApplication &application, const QString &language);
};

#endif // LOCALIZATION_H
