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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Player.h>

////////////////////////////////////////////////////////////
/// Initialize the player
////////////////////////////////////////////////////////////
void PlayerInitialize(struct PlayerData * Player)
{
	Player->Name[0]		= NULLCHAR;
	Player->Desc[0]		= NULLCHAR;
	Player->Active		= false;

	// todo ...
}

////////////////////////////////////////////////////////////
/// Destroy the player
////////////////////////////////////////////////////////////
void PlayerDestroy(struct PlayerData * Player)
{

}

////////////////////////////////////////////////////////////
/// Connect the player
////////////////////////////////////////////////////////////
uint32 PlayerLogin(struct PlayerData * Player)
{
	// todo:

	// check if player exist
	//		send error report

	// check if player is banned
	//		send error report

	// check if is already logged in
	//		send error report

	// ask to the database about player information
	//		create the user / assing fetch data
	//	or (on error)
	//		send error report

	return true;
}

bool PlayerDisconnect(struct PlayerData * Player)
{
	// todo:

	// closes the player (not the connection), go from game mode to account mode

	// update player into database
	// DBPlayerStoreData

	return true;
}

bool PlayerCheckBan(struct PlayerData * Player)
{
	// todo: checks if a player is banned

	return true;
}
