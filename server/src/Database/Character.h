/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2014 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU Affero General Public License as
//  published by the Free Software Foundation, either version 3 of the
//  License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU Affero General Public License for more details.
//
//  You should have received a copy of the GNU Affero General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/> or
//  <http://www.affero.org/oagpl.html>.
/////////////////////////////////////////////////////////////////////////////

#ifndef DATABASE_CHARACTER_H
#define DATABASE_CHARACTER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Player.h>
#include <Database/Npc.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define	CHARACTER_TABLE_DEFAULT		"character"

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct DBCharacterData
{
	uint32						Index;
	uint32						Algin;
	struct DBCharacterAparence
	{
		uint32 todo;
	}							Aparence;

	union
	{
		struct DBPlayerData		Player;
		struct DBNpcData		Npc;
	} Attributes;
};

////////////////////////////////////////////////////////////
/// Load the character from database
////////////////////////////////////////////////////////////
bool DBCharacterGetDataById(struct DBCharacterData * Character, uint32 Index);

////////////////////////////////////////////////////////////
/// Disconnect the character (store it in database)
////////////////////////////////////////////////////////////
bool DBCharacterStoreData(struct DBCharacterData * Character);

////////////////////////////////////////////////////////////
/// Check if a character exist in the database
////////////////////////////////////////////////////////////
bool DBCharacterExist(struct DBCharacterData * Character);

////////////////////////////////////////////////////////////
/// Create a character in the database
////////////////////////////////////////////////////////////
bool DBCharacterCreate(struct DBCharacterData * Character);

////////////////////////////////////////////////////////////
/// Delete a character from the database
////////////////////////////////////////////////////////////
bool DBCharacterDelete(struct DBCharacterData * Character);

#endif // DATABASE_CHARACTER_H
