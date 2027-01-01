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

#include <QMessageBox>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "arraysize.h"
#include "database_commonevents.h"
#include "projectdata.h"
#include "projectdata_commonevent.h"

Database_CommonEvents::Database_CommonEvents(QWidget *parent) : QWidget(parent)
{
	setupUi(this);
	twCommonEventList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
	twCommonEventList->horizontalHeader()->setHidden(true);
	twCommonEventList->verticalHeader()->setHidden(true);
	commonEventRef = NULL;
	ignoreEvents = true;
	setEditorEnabled(false);
}

Database_CommonEvents::~Database_CommonEvents()
{
	if (commonEventRef != NULL)
	{
		delete commonEventRef;
		commonEventRef = NULL;
	}
}

void Database_CommonEvents::setupCommonEvents()
{
	ignoreEvents = true;
	cboxSwitch->clear();
	for (int i = 0; i < ProjectData::numSwitchVariables(); ++i)
		cboxSwitch->addItem(ProjectData::switchVariableIdToString(i));
	updateCommonEventList();
	if (ProjectData::commonEventNames.size() > 0)
		selectCommonEvent(0);
	else
		setEditorEnabled(false);
	ignoreEvents = false;
}

void Database_CommonEvents::shutdownCommonEvents()
{
	if (commonEventRef != NULL)
	{
		delete commonEventRef;
		commonEventRef = NULL;
	}
}

void Database_CommonEvents::on_twCommonEventList_currentCellChanged(int row, int column, int previousRow, int previousColumn)
{
	Q_UNUSED(column);
	Q_UNUSED(previousColumn);
	if (!ignoreEvents && row >= 0 && row != previousRow)
	{
		ignoreEvents = true;
		selectCommonEvent(row);
		ignoreEvents = false;
	}
}

void Database_CommonEvents::on_bArraySize_clicked()
{
	int numEvents = ProjectData::commonEventNames.size();
	ArraySize *arraysize = new ArraySize(numEvents, 0, 5000);
	if (arraysize->exec())
	{
		int newSize = arraysize->getValue();
		if (newSize < numEvents)
		{
			int confirmdelete = QMessageBox::warning(0, tr("Delete Data?"), QString(tr("If you decrease the array size then\nany unsaved changes will be perminately lost.\nIs it ok to delete data?")), QMessageBox::Yes|QMessageBox::No, QMessageBox::No);
			if (confirmdelete == QMessageBox::Yes)
			{
				if (commonEventRef != NULL && newSize <= commonEventRef->getDataID())
				{
					delete commonEventRef;
					commonEventRef = NULL;
				}
				for (int i = numEvents - 1; i >= newSize; --i)
					ProjectData::deleteCommonEvent(i);
			}
		}
		else
		{
			for (int i = numEvents; i < newSize; ++i)
			{
				CommonEvent *commonEvent = new CommonEvent;
				commonEvent->setName(QString("CommonEvent%1").arg(i, 4, 10, QChar('0')));
				ProjectData::addCommonEvent(commonEvent);
				delete commonEvent;
			}
		}
		ignoreEvents = true;
		updateCommonEventList();
		if (ProjectData::commonEventNames.size() == 0)
			setEditorEnabled(false);
		else if (commonEventRef == NULL)
			selectCommonEvent(qMax(0, twCommonEventList->currentRow()));
		ignoreEvents = false;
	}
	delete arraysize;
}

void Database_CommonEvents::on_leName_textChanged(QString text)
{
	if (!ignoreEvents && commonEventRef != NULL)
	{
		int currentRow = commonEventRef->getDataID();
		ignoreEvents = true;
		twCommonEventList->item(currentRow, 0)->setText(QString("%1: %2").arg(currentRow, 4, 10, QChar('0')).arg(text));
		ProjectData::commonEventNames[currentRow] = text;
		(*commonEventRef)->setName(text);
		ignoreEvents = false;
	}
}

void Database_CommonEvents::on_cboxTrigger_currentIndexChanged(int index)
{
	if (!ignoreEvents && commonEventRef != NULL && index >= 0)
		(*commonEventRef)->setTrigger(index);
}

void Database_CommonEvents::on_cbUseSwitch_toggled(bool on)
{
	cboxSwitch->setEnabled(on);
	if (!ignoreEvents && commonEventRef != NULL)
		(*commonEventRef)->setSwitch(on, qMax(0, cboxSwitch->currentIndex()));
}

void Database_CommonEvents::on_cboxSwitch_currentIndexChanged(int index)
{
	if (!ignoreEvents && commonEventRef != NULL && index >= 0)
		(*commonEventRef)->setSwitch(cbUseSwitch->isChecked(), index);
}

void Database_CommonEvents::selectCommonEvent(int row)
{
	if (commonEventRef != NULL)
	{
		delete commonEventRef;
		commonEventRef = NULL;
	}
	if (row < 0 || row >= ProjectData::commonEventNames.size())
	{
		setEditorEnabled(false);
		return;
	}
	commonEventRef = new ProjectData::DataReference<CommonEvent>(row, __FILE__, __LINE__);
	setEditorEnabled(true);
	leName->setText(ProjectData::commonEventNames[row]);
	cboxTrigger->setCurrentIndex((*commonEventRef)->getTrigger());
	cbUseSwitch->setChecked((*commonEventRef)->usesSwitch());
	cboxSwitch->setEnabled(cbUseSwitch->isChecked());
	if ((*commonEventRef)->getSwitchID() < cboxSwitch->count())
		cboxSwitch->setCurrentIndex((*commonEventRef)->getSwitchID());
	int referenceMapID = ProjectData::getSelectedMapID();
	if (!ProjectData::mapExists(referenceMapID))
		referenceMapID = -1;
	if (referenceMapID >= 0)
		lblReferenceMap->setText(QString(tr("Reference map: %1 (event IDs are resolved at runtime on the active map)")).arg(ProjectData::getMapName(referenceMapID)));
	else
		lblReferenceMap->setText(tr("No valid map selected: map-dependent commands are disabled."));
	lwEventCommands->setupView(referenceMapID, 0, (*commonEventRef)->getEvent());
	twCommonEventList->setCurrentCell(row, 0);
}

void Database_CommonEvents::setEditorEnabled(bool enabled)
{
	leName->setEnabled(enabled);
	cboxTrigger->setEnabled(enabled);
	cbUseSwitch->setEnabled(enabled);
	cboxSwitch->setEnabled(enabled && cbUseSwitch->isChecked());
	lwEventCommands->setEnabled(enabled);
	if (!enabled)
	{
		leName->clear();
		lwEventCommands->clear();
	}
}

void Database_CommonEvents::updateCommonEventList()
{
	int numEvents = ProjectData::commonEventNames.size();
	twCommonEventList->setRowCount(numEvents);
	for (int i = 0; i < numEvents; ++i)
	{
		QString text = QString("%1: %2").arg(i, 4, 10, QChar('0')).arg(ProjectData::commonEventNames[i]);
		QTableWidgetItem *item = twCommonEventList->item(i, 0);
		if (item)
			item->setText(text);
		else
		{
			item = new QTableWidgetItem(text);
			item->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
			twCommonEventList->setItem(i, 0, item);
		}
		twCommonEventList->setRowHeight(i, 15);
	}
}
