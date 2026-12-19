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

#include <QStringList>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "projectdata.h"
#include "projectdata_baseevent.h"
#include "projectdata_commonevent.h"
#include "xmlParser.h"
#include "xmlTools.h"

static QStringList triggerNames = QStringList() << "call" << "automatic" << "parallel";

CommonEvent::CommonEvent()
{
	name = "CommonEvent";
	trigger = TRIGGER_CALL;
	useSwitch = false;
	switchID = 0;
	event = new BaseEvent(BaseEvent::COMMONEVENT);
}

CommonEvent::CommonEvent(CommonEvent &other)
{
	name = other.name;
	trigger = other.trigger;
	useSwitch = other.useSwitch;
	switchID = other.switchID;
	event = new BaseEvent(other.event);
}

CommonEvent::CommonEvent(const CommonEvent &other)
{
	name = other.name;
	trigger = other.trigger;
	useSwitch = other.useSwitch;
	switchID = other.switchID;
	event = new BaseEvent(const_cast<BaseEvent*>(other.event));
}

CommonEvent::CommonEvent(XMLNode CommonEventNode)
{
	name = CommonEventNode.getAttribute("name");
	trigger = triggerNames.indexOf(QString(CommonEventNode.getAttribute("trigger")));
	if (trigger < 0)
		trigger = TRIGGER_CALL;
	useSwitch = (QString(CommonEventNode.getAttribute("useSwitch")) == "true");
	switchID = atoi(CommonEventNode.getAttribute("switch"));
	event = new BaseEvent(BaseEvent::COMMONEVENT, CommonEventNode.getChildNode("event"));
}

CommonEvent::CommonEvent(StorageFile &storageFile)
{
	char *temp_string = storageFile.getString();
	name = temp_string;
	delete[] temp_string;
	trigger = storageFile.getSignedInt();
	useSwitch = storageFile.getBool();
	switchID = storageFile.getSignedInt();
	event = new BaseEvent(BaseEvent::COMMONEVENT, storageFile);
}

CommonEvent::~CommonEvent()
{
	if (event != NULL)
	{
		delete event;
		event = NULL;
	}
}

void CommonEvent::saveToStorageFile(StorageFile &storageFile)
{
	storageFile.putString(name.toUtf8().data());
	storageFile.putSignedInt(trigger);
	storageFile.putBool(useSwitch);
	storageFile.putSignedInt(switchID);
	event->saveToStorageFile(storageFile);
}

XMLNode CommonEvent::getCommonEventNode()
{
	char temp_string[32];
	XMLNode TempNode, CommonEventNode = XMLNode::createXMLTopNode("commonevent");
	CommonEventNode.addAttribute("name", name.toUtf8().data());
	CommonEventNode.addAttribute("trigger", triggerNames[trigger].toUtf8().data());
	CommonEventNode.addAttribute("useSwitch", (useSwitch) ? "true":"false");
	sprintf(temp_string, "%d", switchID);
	CommonEventNode.addAttribute("switch", temp_string);
	TempNode = event->getEventNode();
	TempNode.updateName("event");
	CommonEventNode.addChild(TempNode);
	return CommonEventNode;
}

QString CommonEvent::getName()
{
	return name;
}

void CommonEvent::setName(QString value)
{
	name = value;
}

int CommonEvent::getTrigger()
{
	return trigger;
}

void CommonEvent::setTrigger(int value)
{
	trigger = value;
}

bool CommonEvent::usesSwitch()
{
	return useSwitch;
}

int CommonEvent::getSwitchID()
{
	return switchID;
}

void CommonEvent::setSwitch(bool enabled, int id)
{
	useSwitch = enabled;
	switchID = id;
}

BaseEvent *CommonEvent::getEvent()
{
	return event;
}

bool CommonEvent::tryLoad(XMLNode CommonEventNode)
{
	if (!XMLTools::attributeExists(CommonEventNode, "name"))
		return false;
	if (!XMLTools::attributeStringValid(CommonEventNode, "trigger", triggerNames))
		return false;
	if (!XMLTools::attributeStringValid(CommonEventNode, "useSwitch", QStringList() << "true" << "false"))
		return false;
	if (!XMLTools::attributeIntRangeValid(CommonEventNode, "switch", 0, 1000000))
		return false;
	if (!XMLTools::nodeExists(CommonEventNode, "event"))
		return false;
	if (!BaseEvent::tryLoad(CommonEventNode.getChildNode("event"), BaseEvent::COMMONEVENT))
		return false;
	return true;
}
