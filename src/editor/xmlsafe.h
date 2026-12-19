/****************************************************************************
 *  Open RPG Maker is free software: you can redistribute it and/or modify  *
 *  it under the terms of the GNU General Public License as published by    *
 *  the Free Software Foundation, either version 2 of the License, or       *
 *  (at your option) any later version.                                     *
 *                                                                          *
 *  Open RPG Maker is distributed in the hope that it will be useful,       *
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of          *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the           *
 *  GNU General Public License for more details.                            *
 *                                                                          *
 *  You should have received a copy of the GNU General Public License      *
 *  along with Open RPG Maker. If not, see <http://www.gnu.org/licenses/>.  *
 ****************************************************************************/

#ifndef XMLSAFE_H
#define XMLSAFE_H

#include "xmlParser.h"

// XMLNode::getAttribute() returns NULL when the attribute does not exist, which crashes functions
// such as atoi(). This version returns an empty string instead (an old or incomplete settings file
// must not be able to crash the program).
inline const char *safeAttribute(XMLNode node, const char *name)
{
	const char *value = node.getAttribute(name);
	return (value != NULL) ? value : "";
}

#endif // XMLSAFE_H
