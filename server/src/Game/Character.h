/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//	Copyright (C) 2009-2015 Vicente Eduardo Ferrer García (vic798@gmail.com)
//
//	A cross-platform mmorpg which keeps the original essence of
//	Argentum Online as combats, magics, guilds, although it has new
//	implementations as 3D graphics engine, new gameplay,
//	and a better performance, among others.
//
//	GNU Affero General Public License 3.0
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
//
//	Apache 2.0
//
//  Licensed under the Apache License, Version 2.0 (the "License");
//  you may not use this file except in compliance with the License.
//  You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
//  Unless required by applicable law or agreed to in writing, software
//  distributed under the License is distributed on an "AS IS" BASIS,
//  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//  See the License for the specific language governing permissions and
//  limitations under the License.
/////////////////////////////////////////////////////////////////////////////

#ifndef GAME_CHARACTER_H
#define GAME_CHARACTER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/CharacterDef.h>

////////////////////////////////////////////////////////////
// Forward declarations
////////////////////////////////////////////////////////////
struct DBCharacterData;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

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
uinteger CharacterGetSize(uinteger Type);

////////////////////////////////////////////////////////////
/// Convert gamelogic character to database character
////////////////////////////////////////////////////////////
void CharacterToDBCharacter(struct CharacterData * Character, struct DBCharacterData * DBCharacter, uinteger Type);

////////////////////////////////////////////////////////////
/// Convert database character to gamelogic character
////////////////////////////////////////////////////////////
void DBCharacterToCharacter(struct DBCharacterData * DBCharacter, struct CharacterData * Character, uinteger Type);


#endif // GAME_CHARACTER_H
