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

#ifndef GAME_PLAYER_MANAGER_H
#define GAME_PLAYER_MANAGER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/CharacterManager.h>

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct CharacterManagerType PlayerManager;

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define PlayerManagerInitialize() CharacterManagerInitialize(&PlayerManager, GAME_CHARACTER_MANAGER_TYPE_PLAYER)

#define PlayerManagerLoad() CharacterManagerLoad(&PlayerManager)

#define PlayerManagerStore() CharacterManagerStore(&PlayerManager)

#define PlayerManagerDestroy() CharacterManagerDestroy(&PlayerManager)

#define PlayerManagerAdd(Character) CharacterManagerAdd(&PlayerManager, Character)

#define PlayerManagerAddList(DBPlayerList, References) CharacterManagerAddList(&PlayerManager, DBPlayerList, References)

#define PlayerManagerGetByPosition(Position) CharacterManagerGetByPosition(&PlayerManager, Position)

#define PlayerManagerGetById(Id) CharacterManagerGetById(&PlayerManager, Id)

#define PlayerManagerRemoveById() CharacterManagerRemoveById(&PlayerManager, Id)

#define PlayerManagerRemove(Character) CharacterManagerRemove(&PlayerManager, Character)

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Find list of players form account id
////////////////////////////////////////////////////////////
void PlayerManagerGetByAccountId(uint32 AccountId, uint32 * Ids, uint32 * Size);

#endif // GAME_PLAYER_MANAGER_H
