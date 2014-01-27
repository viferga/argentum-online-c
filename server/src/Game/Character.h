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

#ifndef GAME_CHARACTER_H
#define GAME_CHARACTER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define CHARACTER_TYPE_PLAYER		0x00
#define CHARACTER_TYPE_NPC			0x01

#define CHARACTER_ALGIN_NEUTRAL		0x00
#define CHARACTER_ALGIN_CRIMINAL	0x01
#define CHARACTER_ALGIN_CIVIL		0x02

#define CHARACTER_STATS_MIN			0x00	///< Stats Definitions
#define CHARACTER_STATS_MAX			0x01
#define CHARACTER_STATS_COUNT		0x02

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct CharacterAparenceInfo
{
	uint32 Head;
	uint32 Body;
	uint32 Footwear;
};

struct CharacterAparence
{
	uint32 Head;
	uint32 Body;

	uint32 Helmet;
	uint32 Weapon;
	uint32 Shield;

	uint32 Footwear;
};

////////////////////////////////////////////////////////////
// Concrete character headers
////////////////////////////////////////////////////////////
#include <Game/Player.h>
#include <Game/Npc.h>

struct CharacterData
{
	uint32						Index;
	uint32						Algin;
	struct CharacterAparence	Aparence;
	uint32						Type;

	union
	{
		struct PlayerData		Player;
		struct NpcData			Npc;
	} Attributes;
};

////////////////////////////////////////////////////////////
/// Initialize the character
////////////////////////////////////////////////////////////
void CharacterInitialize(struct CharacterData * Character, uint32 Type);

////////////////////////////////////////////////////////////
/// Create the character
////////////////////////////////////////////////////////////
uint32 CharacterCreate(struct CharacterData * Character);

////////////////////////////////////////////////////////////
/// Destroy the character
////////////////////////////////////////////////////////////
void CharacterDestroy(struct CharacterData * Character);

#endif // GAME_CHARACTER_H
