#ifndef GAMEDISK_H
#define GAMEDISK_H

#include <QString>

class GameDisk
{
	public:
		static bool create(const QString &projectPath, const QString &destination, QString &error);
};

#endif // GAMEDISK_H
