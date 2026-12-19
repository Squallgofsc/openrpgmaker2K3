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

#ifndef PROJECTDATA_COMMONEVENT_H
#define PROJECTDATA_COMMONEVENT_H

#include <QString>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "storagefile.h"
#include "xmlParser.h"

class BaseEvent;

class CommonEvent
{
	public:
		friend class ProjectData;
		enum Trigger {TRIGGER_CALL=0, TRIGGER_AUTOMATIC=1, TRIGGER_PARALLEL=2};
		CommonEvent();
		CommonEvent(CommonEvent &other);
		CommonEvent(const CommonEvent &other);
		CommonEvent(XMLNode CommonEventNode);
		CommonEvent(StorageFile &storageFile);
		~CommonEvent();
		void saveToStorageFile(StorageFile &storageFile);
		XMLNode getCommonEventNode();
		QString getName();
		void setName(QString value);
		int getTrigger();
		void setTrigger(int value);
		bool usesSwitch();
		int getSwitchID();
		void setSwitch(bool enabled, int switchID);
		BaseEvent *getEvent();
		static bool tryLoad(XMLNode CommonEventNode);
	private:
		QString name;
		int trigger;
		bool useSwitch;
		int switchID;
		BaseEvent *event;
};

#endif // PROJECTDATA_COMMONEVENT_H
