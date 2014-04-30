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
#include <Database/Query.h>

////////////////////////////////////////////////////////////
/// Load all players from database
////////////////////////////////////////////////////////////
bool DBPlayerLoadList(Vector DBPlayerList)
{

	// todo

	return false;
}

////////////////////////////////////////////////////////////
/// Reload all players from database
////////////////////////////////////////////////////////////
bool DBPlayerReloadList(Vector DBPlayerList)
{

	// todo

	return false;
}

////////////////////////////////////////////////////////////
/// Store players to database
////////////////////////////////////////////////////////////
bool DBPlayerStoreList(Vector DBPlayerList)
{
	// todo

	return false;
}

////////////////////////////////////////////////////////////
/// Load the player from database
////////////////////////////////////////////////////////////
bool DBPlayerLoadById(struct DBCharacterData * Character, uint32 Index)
{
	// todo

	return false;
}

////////////////////////////////////////////////////////////
/// Load the player from row of database
////////////////////////////////////////////////////////////
bool DBPlayerLoadByRow(void * Row, struct DBCharacterData * Character)
{
	// todo

	return false;
}

/*
////////////////////////////////////////////////////////////
/// Load the player from database
////////////////////////////////////////////////////////////
bool DBPlayerGetData(struct DBCharacterData * Character, Id)
{
	// todo

	void * Result = Query("SELECT * FROM `%s` WHERE name='%s'", DB_PLAYER_TABLE_DEFAULT, Name);

	if (Result)
	{
		void * Row = QueryGetRow(Result);

		if (Row)
		{
			// Get player data
			QueryGetField(Row, , , &Account->Active);

			// Release query
			QueryRelease(Result);

			return true;
		}
		else
		{
			// Release query
			QueryRelease(Result);

			return false;
		}

	}

	return false;
}
*/

////////////////////////////////////////////////////////////
/// Disconnect the player (store it in database)
////////////////////////////////////////////////////////////
bool DBPlayerStore(struct DBCharacterData * Character)
{
	// todo

	return true;
}

////////////////////////////////////////////////////////////
/// Set activate flag in database
////////////////////////////////////////////////////////////
void DBPlayerActive(struct DBCharacterData * Character)
{
	struct DBPlayerData * DBPlayer = &Character->Attributes.Player;

	// Make the query to database
    void * Result = Query("UPDATE `%s` SET active='%d' WHERE name='%s'", DB_PLAYER_TABLE_DEFAULT, DBPlayer->Active, DBPlayer->Name);

	// Release query and return the result
    if (Result)
	{
		QueryRelease(Result);

		return true;
	}
	else
	{
		QueryRelease(Result);

		return false;
	}
}

////////////////////////////////////////////////////////////
/// Check if a player exists in the database
////////////////////////////////////////////////////////////
bool DBPlayerExist(struct DBCharacterData * Character)
{
	struct DBPlayerData * DBPlayer = &Character->Attributes.Player;

	void * Result = Query("SELECT id FROM `%s` WHERE name='%s'", DB_PLAYER_TABLE_DEFAULT, DBPlayer->Name);

	if (Result)
	{
		// Release the query
		QueryRelease(Result);

		return true;
	}

	return false;
}

bool DBPlayerCreate(struct DBCharacterData * Character)
{
	// todo: creates a new player and saves de values from input player (User)

	return true;
}

bool DBPlayerDelete(struct DBCharacterData * Character)
{
	// todo: removes a player from database

	return true;
}

