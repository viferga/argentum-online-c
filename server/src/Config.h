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

#ifndef CONFIG_H
#define CONFIG_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Portability/Type.h>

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
