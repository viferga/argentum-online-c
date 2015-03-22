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
#include <Game/Character.h>
#include <Database/Player.h>

////////////////////////////////////////////////////////////
/// Initialize the player
////////////////////////////////////////////////////////////
void PlayerInitialize(struct CharacterData * Character)
{
	struct PlayerData * Player = &Character->Attributes.Player;

	Player->Name[0]		= NULLCHAR;
	Player->Desc[0]		= NULLCHAR;
	Player->Active		= false;

	// todo ...
}

////////////////////////////////////////////////////////////
/// Destroy the player
////////////////////////////////////////////////////////////
void PlayerDestroy(struct CharacterData * Character)
{
	struct PlayerData * Player = &Character->Attributes.Player;

}

////////////////////////////////////////////////////////////
/// Connect the player
////////////////////////////////////////////////////////////
uint32 PlayerLogin(struct CharacterData * Character)
{
	struct PlayerData * Player = &Character->Attributes.Player;

	if (Player->Ban)
	{
		return PLAYER_LOG_IN_ERROR_BAN;
	}

	if (Player->Active)
	{
		return PLAYER_LOG_IN_ERROR_LOGGED;
	}

	Player->Active = true;

	// Set active flag into database
	#if COMPILE_TYPE != DEBUG_MODE
	{
		struct DBCharacterData DBCharacter;

		PlayerToDBCharacter(Character, &DBCharacter);

		DBPlayerActive(&DBCharacter);
	}
	#endif

	// todo: Insert player into scene

	return PLAYER_LOG_IN_ERROR_NONE;
}

bool PlayerDisconnect(struct CharacterData * Character)
{
	// todo
	struct DBCharacterData DBCharacter;
	struct PlayerData * Player = &Character->Attributes.Player;

	// Check if user can exit or not
	// {

	// Close the player
	Player->Active = false;

	// Convert character to database object
	PlayerToDBCharacter(Character, &DBCharacter);

	// Update player into database
	DBPlayerStore(&DBCharacter);

	// todo: Remove player from scene

	// }

	return true;
}

bool PlayerCheckBan(struct CharacterData * Character)
{
	// todo: checks if a player is banned

	return true;
}
