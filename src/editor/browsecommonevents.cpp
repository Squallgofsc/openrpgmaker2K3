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

#include <QCoreApplication>
#include "browsecommonevents.h"
#include "projectdata.h"

BrowseCommonEvents::BrowseCommonEvents(int referenceMapID, QWidget *parent) : BrowseMapEvents(parent)
{
	setWindowTitle(QCoreApplication::translate("BrowseCommonEvents", "Browse Common Event Commands"));
	if (ProjectData::mapExists(referenceMapID))
		return;
	QList<QPushButton*> unavailable;
	unavailable << bCallMapEvent << bChangeEventLocation << bConditionalBranch << bFlashSprite
		<< bHideLayer << bShowLayer << bMoveEvent << bPanScreen << bShowBattleAnimation << bStoreEventID;
	for (int i = 0; i < unavailable.size(); ++i)
	{
		unavailable[i]->setEnabled(false);
		unavailable[i]->setToolTip(QCoreApplication::translate("BrowseCommonEvents", "Not available: no map is selected (or the selected map was deleted)."));
	}
}
