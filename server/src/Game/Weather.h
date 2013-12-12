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

#ifndef GAME_WEATHER_H
#define GAME_WEATHER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define WEATHER_TYPE_INDOORS	0x01 << 0x00 ///< Disables weather
#define WEATHER_TYPE_SUNNY		0x01 << 0x01 ///< Sunny
#define WEATHER_TYPE_CLOUDY		0x01 << 0x02 ///< Cloudy
#define WEATHER_TYPE_RAINY		0x01 << 0x03 ///< Rainy
#define WEATHER_TYPE_STORMY		0x01 << 0x04 ///< Stormy
#define WEATHER_TYPE_WINDY		0x01 << 0x05 ///< Windy
#define WEATHER_TYPE_SNOWY		0x01 << 0x06 ///< Snowy
#define WEATHER_TYPE_FOGGY		0x01 << 0x07 ///< Foggy
#define WEATHER_TYPE_CUSTOM		0x01 << 0x08 ///< Custom weather

// todo

#endif // GAME_WEATHER_H