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
#include <Game/CharacterDef.h>

////////////////////////////////////////////////////////////
/// Initialize the character
////////////////////////////////////////////////////////////
void CharacterInitialize(struct CharacterData * Character, uint32 Type);

////////////////////////////////////////////////////////////
/// Create the character
////////////////////////////////////////////////////////////
struct CharacterData * CharacterCreate(uint32 Type);

////////////////////////////////////////////////////////////
/// Destroy the character
////////////////////////////////////////////////////////////
void CharacterDestroy(struct CharacterData * Character);

////////////////////////////////////////////////////////////
/// Get size of a character
////////////////////////////////////////////////////////////
uint32 CharacterGetSize(uint32 Type);

////////////////////////////////////////////////////////////
/// Convert gamelogic character to database character
////////////////////////////////////////////////////////////
void CharacterToDBCharacter(struct CharacterData * Character, struct DBCharacterData * DBCharacter, uint32 Type);

////////////////////////////////////////////////////////////
/// Convert database character to gamelogic character
////////////////////////////////////////////////////////////
void DBCharacterToCharacter(struct DBCharacterData * DBCharacter, struct CharacterData * Character, uint32 Type);


#endif // GAME_CHARACTER_H
