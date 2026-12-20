#ifndef ENGINE_H
#define ENGINE_H

#include <QHash>
#include <QImage>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QWidget>

class QXmlStreamReader;

class Engine : public QWidget
{
	public:
		Engine(QWidget *parent=nullptr);
		bool loadProject(const QString &projectPath);
		QString errorString() const;
		int getPlayerX() const {return playerX;}
		int getPlayerY() const {return playerY;}
		QString getCurrentMessage() const {return currentMessage;}
		bool isMessageVisible() const {return messageVisible;}
	protected:
		void paintEvent(QPaintEvent *event) override;
		void keyPressEvent(QKeyEvent *event) override;
	private:
		struct TileRef
		{
			int tilesetID = 0;
			int tileID = 0;
			int flags = 0;
			unsigned int passability = 0;
			unsigned char phaseDirections[24] = {};
		};
		struct EventCommand
		{
			QString type;
			QString message;
		};
		struct EventPage
		{
			QString triggerCondition = QStringLiteral("actionKey");
			QVector<EventCommand> commands;
		};
		struct MapEventData
		{
			QString name;
			int x = 0;
			int y = 0;
			QVector<EventPage> pages;
		};
		struct Layer
		{
			QString name;
			bool visible = true;
			QVector<TileRef> tiles;
		};
		struct MapData
		{
			int id = 0;
			QString name;
			int width = 0;
			int height = 0;
			QVector<Layer> layers;
			QVector<EventCommand> onLoadCommands;
			QVector<MapEventData> events;
		};
		struct Tileset
		{
			QString name;
			QStringList tileFiles;
		};
		bool loadSystem();
		bool loadTilesets();
		bool loadMaps();
		bool readTileset(const QString &fileName, Tileset &tileset);
		bool readMap(const QString &fileName, MapData &map);
		bool readEvents(const QString &fileName, MapData &map);
		bool readMapEvent(QXmlStreamReader &reader, MapEventData &event);
		bool readEventPage(QXmlStreamReader &reader, EventPage &page);
		bool readCommandList(QXmlStreamReader &reader, QVector<EventCommand> &commands);
		bool decodeLayer(const QString &text, int width, int height, Layer &layer);
		QString resolveResource(const QString &path) const;
		QImage tileImage(int tilesetID, int tileID);
		MapData *currentMap();
		const MapData *currentMap() const;
		bool canMove(int dx, int dy) const;
		void movePlayer(int dx, int dy);
		void activateEvent();
		void runMapLoadEvents();
		void runCommands(const QVector<EventCommand> &commands);
		void queueMessage(const QString &message);
		void showNextMessage();
		void changeMap(int delta);
		void updateWindowTitle();
		QString projectPath;
		QString globalDataPath;
		QVector<MapData> maps;
		QVector<Tileset> tilesets;
		QHash<QString, QImage> imageCache;
		int currentMapIndex = 0;
		int playerX = 0;
		int playerY = 0;
		int playerDirection = 2;
		QStringList messageQueue;
		QString currentMessage;
		bool messageVisible = false;
		int startMapID = 0;
		int startX = 0;
		int startY = 0;
		QString error;
};

#endif // ENGINE_H
