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

#include <QComboBox>
#include <QHeaderView>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QTableWidgetItem>
#include "arraysize.h"
#include "database_monstergroups.h"
#include "projectdata.h"
#include "projectdata_monstergroup.h"

Database_MonsterGroups::Database_MonsterGroups(QWidget *parent) : QWidget(parent)
{
	setupUi(this);
	monsterGroupRef = NULL;
	ignoreEvents = true;
	twMonsterLayout->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
	twMonsterLayout->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
	twMonsterLayout->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
	setEditorEnabled(false);
}

Database_MonsterGroups::~Database_MonsterGroups()
{
	if (monsterGroupRef != NULL)
	{
		delete monsterGroupRef;
		monsterGroupRef = NULL;
	}
}

void Database_MonsterGroups::setupMonsterGroups()
{
	ignoreEvents = true;
	updateMonsterList();
	updateMonsterGroupList();
	ignoreEvents = false;
	if (ProjectData::monsterGroupNames.size() > 0)
		selectMonsterGroup(0);
	else
		setEditorEnabled(false);
}

void Database_MonsterGroups::shutdownMonsterGroups()
{
	ignoreEvents = true;
	if (monsterGroupRef != NULL)
	{
		delete monsterGroupRef;
		monsterGroupRef = NULL;
	}
}

void Database_MonsterGroups::on_lwMonsterGroupList_itemSelectionChanged()
{
	if (!ignoreEvents)
		selectMonsterGroup(lwMonsterGroupList->currentRow());
}

void Database_MonsterGroups::on_bArraySize_clicked()
{
	int numGroups = ProjectData::monsterGroupNames.size();
	ArraySize *arraysize = new ArraySize(numGroups, 0, 5000, this);
	if (arraysize->exec())
	{
		int newSize = arraysize->getValue();
		if (newSize < numGroups)
		{
			int confirmdelete = QMessageBox::warning(this, tr("Delete Data?"), QString(tr("If you decrease the array size then\nany unsaved changes will be permanently lost.\nIs it ok to delete data?")), QMessageBox::Yes|QMessageBox::No, QMessageBox::No);
			if (confirmdelete == QMessageBox::Yes)
			{
				if (monsterGroupRef != NULL && newSize <= monsterGroupRef->getDataID())
				{
					delete monsterGroupRef;
					monsterGroupRef = NULL;
				}
				for (int i = numGroups - 1; i >= newSize; --i)
					ProjectData::deleteMonsterGroup(i);
			}
		}
		else
		{
			for (int i = numGroups; i < newSize; ++i)
			{
				MonsterGroup *monsterGroup = new MonsterGroup;
				monsterGroup->setName(QString("MonsterGroup%1").arg(i, 4, 10, QChar('0')));
				monsterGroup->resizeHabitat(ProjectData::terrainNames.size());
				ProjectData::addMonsterGroup(monsterGroup);
				delete monsterGroup;
			}
		}
		int selectedRow = lwMonsterGroupList->currentRow();
		ignoreEvents = true;
		updateMonsterGroupList();
		ignoreEvents = false;
		if (ProjectData::monsterGroupNames.size() == 0)
			setEditorEnabled(false);
		else
			selectMonsterGroup(qBound(0, selectedRow, ProjectData::monsterGroupNames.size() - 1));
	}
	delete arraysize;
}

void Database_MonsterGroups::on_leName_textChanged(QString text)
{
	if (!ignoreEvents && monsterGroupRef != NULL)
	{
		int currentRow = monsterGroupRef->getDataID();
		if (currentRow < 0 || currentRow >= ProjectData::monsterGroupNames.size())
			return;
		ignoreEvents = true;
		QListWidgetItem *item = lwMonsterGroupList->item(currentRow);
		if (item != NULL)
			item->setText(QString("%1: %2").arg(currentRow, 4, 10, QChar('0')).arg(text));
		ProjectData::monsterGroupNames[currentRow] = text;
		(*monsterGroupRef)->setName(text);
		ignoreEvents = false;
	}
}

void Database_MonsterGroups::on_cboxAlignment_currentIndexChanged(int index)
{
	if (!ignoreEvents && monsterGroupRef != NULL && index >= 0)
		(*monsterGroupRef)->setAlignment(index);
}

void Database_MonsterGroups::on_lwHabitat_itemChanged(QListWidgetItem *item)
{
	if (!ignoreEvents && monsterGroupRef != NULL && item != NULL)
	{
		int terrainID = lwHabitat->row(item);
		(*monsterGroupRef)->setHabitat(terrainID, item->checkState() == Qt::Checked);
	}
}

void Database_MonsterGroups::on_twMonsterLayout_itemChanged(QTableWidgetItem *item)
{
	if (ignoreEvents || monsterGroupRef == NULL || item == NULL)
		return;
	int row = twMonsterLayout->row(item);
	int column = twMonsterLayout->column(item);
	MonsterGroup::MonsterPosition *position = (*monsterGroupRef)->getMonsterPositionPointer(row);
	if (position == NULL || (column != 1 && column != 2))
		return;
	bool ok = false;
	int value = item->text().toInt(&ok);
	if (!ok)
	{
		ignoreEvents = true;
		item->setText(QString::number(column == 1 ? position->x : position->y));
		ignoreEvents = false;
		return;
	}
	if (column == 1)
		position->x = value;
	else
		position->y = value;
}

void Database_MonsterGroups::on_bAddMonster_clicked()
{
	if (monsterGroupRef == NULL || ProjectData::monsterNames.size() == 0)
		return;
	MonsterGroup::MonsterPosition position;
	position.monsterID = qMax(0, cboxMonster->currentIndex());
	position.x = 0;
	position.y = 0;
	(*monsterGroupRef)->addMonster(position);
	updateMonsterLayout();
}

void Database_MonsterGroups::on_bDeleteMonster_clicked()
{
	if (monsterGroupRef == NULL)
		return;
	int row = twMonsterLayout->currentRow();
	if (row >= 0)
	{
		(*monsterGroupRef)->deleteMonsterPosition(row);
		updateMonsterLayout();
	}
}

void Database_MonsterGroups::selectMonsterGroup(int row)
{
	if (monsterGroupRef != NULL)
	{
		delete monsterGroupRef;
		monsterGroupRef = NULL;
	}
	if (row < 0 || row >= ProjectData::monsterGroupNames.size())
	{
		setEditorEnabled(false);
		return;
	}
	monsterGroupRef = new ProjectData::DataReference<MonsterGroup>(row, __FILE__, __LINE__);
	(*monsterGroupRef)->resizeHabitat(ProjectData::terrainNames.size());
	setEditorEnabled(true);
	ignoreEvents = true;
	leName->setText(ProjectData::monsterGroupNames[row]);
	cboxAlignment->setCurrentIndex((*monsterGroupRef)->getAlignment());
	updateHabitatList();
	updateMonsterLayout();
	lwMonsterGroupList->setCurrentRow(row);
	ignoreEvents = false;
}

void Database_MonsterGroups::updateMonsterGroupList()
{
	int currentRow = lwMonsterGroupList->currentRow();
	lwMonsterGroupList->clear();
	for (int i = 0; i < ProjectData::monsterGroupNames.size(); ++i)
	{
		QListWidgetItem *item = new QListWidgetItem(QString("%1: %2").arg(i, 4, 10, QChar('0')).arg(ProjectData::monsterGroupNames[i]));
		item->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled);
		lwMonsterGroupList->addItem(item);
	}
	if (lwMonsterGroupList->count() > 0)
	{
		if (currentRow < 0 || currentRow >= lwMonsterGroupList->count())
			currentRow = 0;
		lwMonsterGroupList->setCurrentRow(currentRow);
	}
}

void Database_MonsterGroups::updateMonsterList()
{
	cboxMonster->clear();
	for (int i = 0; i < ProjectData::monsterNames.size(); ++i)
		cboxMonster->addItem(QString("%1: %2").arg(i, 4, 10, QChar('0')).arg(ProjectData::monsterNames[i]));
	bAddMonster->setEnabled(monsterGroupRef != NULL && ProjectData::monsterNames.size() > 0);
}

void Database_MonsterGroups::updateHabitatList()
{
	lwHabitat->clear();
	for (int i = 0; i < ProjectData::terrainNames.size(); ++i)
	{
		QListWidgetItem *item = new QListWidgetItem(QString("%1: %2").arg(i, 4, 10, QChar('0')).arg(ProjectData::terrainNames[i]));
		item->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled|Qt::ItemIsUserCheckable);
		item->setCheckState(monsterGroupRef != NULL && (*monsterGroupRef)->getHabitat(i) ? Qt::Checked : Qt::Unchecked);
		lwHabitat->addItem(item);
	}
}

void Database_MonsterGroups::updateMonsterLayout()
{
	twMonsterLayout->clearContents();
	twMonsterLayout->setRowCount(0);
	if (monsterGroupRef == NULL)
		return;
	int count = (*monsterGroupRef)->getMonsterPositionCount();
	twMonsterLayout->setRowCount(count);
	for (int row = 0; row < count; ++row)
	{
		MonsterGroup::MonsterPosition *position = (*monsterGroupRef)->getMonsterPositionPointer(row);
		if (position == NULL)
			continue;
		QComboBox *monsterBox = new QComboBox(twMonsterLayout);
		for (int i = 0; i < ProjectData::monsterNames.size(); ++i)
			monsterBox->addItem(QString("%1: %2").arg(i, 4, 10, QChar('0')).arg(ProjectData::monsterNames[i]));
		monsterBox->setEnabled(ProjectData::monsterNames.size() > 0);
		if (position->monsterID >= 0 && position->monsterID < ProjectData::monsterNames.size())
			monsterBox->setCurrentIndex(position->monsterID);
		connect(monsterBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, row](int index) {
			if (!ignoreEvents && monsterGroupRef != NULL)
			{
				MonsterGroup::MonsterPosition *position = (*monsterGroupRef)->getMonsterPositionPointer(row);
				if (position != NULL)
					position->monsterID = index;
			}
		});
		twMonsterLayout->setCellWidget(row, 0, monsterBox);
		QTableWidgetItem *xItem = new QTableWidgetItem(QString::number(position->x));
		xItem->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled|Qt::ItemIsEditable);
		twMonsterLayout->setItem(row, 1, xItem);
		QTableWidgetItem *yItem = new QTableWidgetItem(QString::number(position->y));
		yItem->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled|Qt::ItemIsEditable);
		twMonsterLayout->setItem(row, 2, yItem);
	}
}

void Database_MonsterGroups::setEditorEnabled(bool enabled)
{
	leName->setEnabled(enabled);
	cboxAlignment->setEnabled(enabled);
	cboxMonster->setEnabled(enabled && ProjectData::monsterNames.size() > 0);
	bAddMonster->setEnabled(enabled && ProjectData::monsterNames.size() > 0);
	bDeleteMonster->setEnabled(enabled);
	twMonsterLayout->setEnabled(enabled);
	lwHabitat->setEnabled(enabled);
	if (!enabled)
	{
		leName->clear();
		lwHabitat->clear();
		twMonsterLayout->clearContents();
		twMonsterLayout->setRowCount(0);
	}
}
