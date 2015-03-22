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

#ifndef CONFIG_H
#define CONFIG_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Project definitions
////////////////////////////////////////////////////////////
#define APPLICATION_SERVER
#define APPLICATION_NAME			"Argentum Online C Server"
#define APPLICATION_VERSION			"0.1.0"
#define APPLICATION_COMPANY			"Parra Studios"
#define APPLICATION_MAJOR_VERSION	0x00
#define APPLICATION_MINOR_VERSION	0x01
#define APPLICATION_MICRO_VERSION 	0x0B
#define APPLICATION_VERSION_HEX		((APPLICATION_MAJOR_VERSION << 16) | \
									(APPLICATION_MINOR_VERSION << 8) | \
									(APPLICATION_MICRO_VERSION))

#define APPLICATION_VERSION_CHECK(Major, Minor, Micro) \
	((Major == APPLICATION_MAJOR_VERSION) && \
	 (Minor == APPLICATION_MINOR_VERSION) && \
	 (Micro == APPLICATION_MICRO_VERSION))

#endif // CONFIG_H
