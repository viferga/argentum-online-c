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
#include <Game/CharacterManager.h>

////////////////////////////////////////////////////////////
/// Gets concrete object type from manager
////////////////////////////////////////////////////////////
uint32 CharacterManagerTypeImpl(struct CharacterManagerType * Manager)
{
	switch (Manager->Type)
	{
		case GAME_CHARACTER_MANAGER_TYPE_PLAYER :
		{
			return CHARACTER_TYPE_PLAYER;
		}

		case GAME_CHARACTER_MANAGER_TYPE_NPC :
		{
			return CHARACTER_TYPE_NPC;
		}
	}

	return CHARACTER_TYPE_INVALID;
}

////////////////////////////////////////////////////////////
/// Create a new character
////////////////////////////////////////////////////////////
struct CharacterData * CharacterManagerCreate(struct CharacterManagerType * Manager)
{
	uint32 CharacterType = CharacterManagerTypeImpl(Manager);

	struct CharacterData * Character = CharacterCreate(CharacterType);

	if (Character)
	{
		CharacterInitialize(Character, CharacterType);

		return Character;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Get a character by id
////////////////////////////////////////////////////////////
struct CharacterData * CharacterManagerGetById(struct CharacterManagerType * Manager, uint32 Id)
{
	uint32 i;

	for (i = 0; i < VectorSize(Manager->CharacterData); i++)
	{
		if ((VectorAtT(Manager->CharacterData, i, struct CharacterData)).Index == Id)
		{
			return VectorAt(Manager->CharacterData, i);
		}
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Remove a character from manager by its id
////////////////////////////////////////////////////////////
void CharacterManagerRemoveById(struct CharacterManagerType * Manager, uint32 Id)
{
	uint32 i;

	for (i = 0; i < VectorSize(Manager->CharacterData); i++)
	{
		struct CharacterData * Character = VectorAt(Manager->CharacterData, i);

		if (Character->Index == Id)
		{
			CharacterDestroy(Character);

			VectorErase(Manager->CharacterData, i);
		}
	}
}

////////////////////////////////////////////////////////////
/// Remove a character from manager
////////////////////////////////////////////////////////////
void CharacterManagerRemove(struct CharacterManagerType * Manager, struct CharacterData * Character)
{
	CharacterManagerRemoveById(Manager, Character->Index);
}