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

#ifndef	HELLO_WORLD_PLUGIN_H
#define HELLO_WORLD_PLUGIN_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Plugin/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Hello world example function
////////////////////////////////////////////////////////////
PLUGIN_API_EXPORT uint32 fnHelloWorld();

////////////////////////////////////////////////////////////
// Define plugin connection implementation
////////////////////////////////////////////////////////////

//PLUGIN_DEFINE_CONNECTION(HelloWorldConnect);

////////////////////////////////////////////////////////////
// Define plugin implementation
////////////////////////////////////////////////////////////

//PLUGIN_DEFINE_IMPLEMENTATION("HelloWorldPlugin", "1.0.0", PLUGIN_PROGRAMMING_LANGUAGE_C, HelloWorldConnect);

#endif // HELLO_WORLD_PLUGIN_H
