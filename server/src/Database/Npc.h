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

#ifndef DATABASE_NPC_H
#define DATABASE_NPC_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Character.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define	NPC_TABLE_DEFAULT	"npc"

////////////////////////////////////////////////////////////
/// Load the npc from database
////////////////////////////////////////////////////////////
bool DBNpcGetDataById(struct CharacterData * Character, uint32 Index);

////////////////////////////////////////////////////////////
/// Disconnect the npc (store it in database)
////////////////////////////////////////////////////////////
bool DBNpcStoreData(struct CharacterData * Character);

////////////////////////////////////////////////////////////
/// Check if a npc exist in the database
////////////////////////////////////////////////////////////
bool DBNpcExist(struct CharacterData * Character);

////////////////////////////////////////////////////////////
/// Create a npc in the database
////////////////////////////////////////////////////////////
bool DBNpcCreate(struct CharacterData * Character);

////////////////////////////////////////////////////////////
/// Delete a npc from the database
////////////////////////////////////////////////////////////
bool DBNpcDelete(struct CharacterData * Character);

#endif // DATABASE_NPC_H
