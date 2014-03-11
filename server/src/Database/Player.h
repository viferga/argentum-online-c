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

#ifndef DATABASE_PLAYER_H
#define DATABASE_PLAYER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Character.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define	PLAYER_TABLE_DEFAULT			"player"

// todo: finish all fields

#define DB_PLAYER_FIELD_ID				0x00
#define DB_PLAYER_FIELD_NAME			0x01

#define DB_PLAYER_FIELD_HEAD			0x06
#define DB_PLAYER_FIELD_BODY			0x07

#define DB_PLAYER_FIELD_LEVEL			0x0F

#define DB_PLAYER_FIELD_GOLD			0x11

#define DB_PLAYER_FIELD_FOOTWEAR		0x15

#define DB_PLAYER_FIELD_MINHP			0x17

////////////////////////////////////////////////////////////
/// Load the player from database
////////////////////////////////////////////////////////////
bool DBPlayerGetDataById(struct PlayerData * Player, uint32 Index);

////////////////////////////////////////////////////////////
/// Disconnect the player (store it in database)
////////////////////////////////////////////////////////////
bool DBPlayerStoreData(struct PlayerData * Player);

////////////////////////////////////////////////////////////
/// Check if a player exist in the database
////////////////////////////////////////////////////////////
bool DBPlayerExist(struct PlayerData * Player);

////////////////////////////////////////////////////////////
/// Create a player in the database
////////////////////////////////////////////////////////////
bool DBPlayerCreate(struct PlayerData * Player);

////////////////////////////////////////////////////////////
/// Delete a player from the database
////////////////////////////////////////////////////////////
bool DBPlayerDelete(struct PlayerData * Player);

#endif // DATABASE_PLAYER_H

