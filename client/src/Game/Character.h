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
// Member data
////////////////////////////////////////////////////////////
struct Char
{
	uint16 Body, Head, Helmet, Weapon, Shield;	///< Appearance

};

/*
enum CharControls
{
	Up = 1 << 0,
	Down = 1 << 1,
	Left = 1 << 2,
	Right = 1 << 3,
	
	UpLeft = Up | Left,
	UpRight = Up | Right,
	DownLeft = Down | Left,
	DownRight = Down | Right,
	
	// Invalid controls
	UpDown = Up | Down,
	LeftRight = Right | Left
};
http://jonmacey.blogspot.com.es/search?updated-max=2012-02-17T04:22:00-08:00&max-results=7&start=14&by-date=false
*/

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Character create
////////////////////////////////////////////////////////////
struct Char * CharacterCreate();

////////////////////////////////////////////////////////////
/// Character initialize
////////////////////////////////////////////////////////////
void CharacterInitialize(uint16 Body, uint16 Head, uint16 Helmet, uint16 Weapon, uint16 Shield);

////////////////////////////////////////////////////////////
/// Character erase
////////////////////////////////////////////////////////////
void CharacterErase(struct Char * Character);

////////////////////////////////////////////////////////////
/// Character destroy
////////////////////////////////////////////////////////////
void CharacterDestroy(struct Char * Character);

#endif // GAME_CHARACTER_H
