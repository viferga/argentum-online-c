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

#ifndef GAME_NPC_H
#define GAME_NPC_H

////////////////////////////////////////////////////////////
// Header constraints
////////////////////////////////////////////////////////////
#ifndef GAME_CHARACTER_H
#	error Game/Character must be included instead
#endif

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/NpcDef.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define NpcGetSize() CharacterGetSize(CHARACTER_TYPE_NPC)

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct NpcStats
{
	uint16	Level;

	bool	Paralized;

	uint16	Hp[NPC_STATS_COUNT];
	uint16	Hit[NPC_STATS_COUNT];
	uint16	Defense[NPC_STATS_COUNT];
	uint16	MagicDefense[NPC_STATS_COUNT];
};

struct NpcFlags
{
	bool	Magic;
	bool	ParalysisResistant;
};

struct NpcData
{
	struct NpcStats	Stats;
	struct NpcFlags	Flags;
};

////////////////////////////////////////////////////////////
/// Initialize the npc
////////////////////////////////////////////////////////////
void NpcInitialize(struct CharacterData * Character);

////////////////////////////////////////////////////////////
/// Destroy the npc
////////////////////////////////////////////////////////////
void NpcDestroy(struct CharacterData * Character);

#endif // GAME_NPC_H
