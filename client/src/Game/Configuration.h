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

#ifndef GAME_CONFIGURATION_H
#define GAME_CONFIGURATION_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <Window/Window.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define CONFIG_PATH				"data/config"
#define CONFIG_ERROR			-1
#define CONFIG_LANGUAGE			0x00
#define CONFIG_WINDOW_MODE		0x01
#define CONFIG_WINDOW_BPP		0x02
#define CONFIG_WINDOW_VSYNC		0x03

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Config
{
	uint32 Language;			///< (Spanish, English)
	enum Style WindowStyle;		///< (NonStyle, Fullscreen)
	uint32 BitsPerPixel;		///< (16, 24, 32)
	bool Vsync;					///< (enabled, disabled)
	char Name[0x40];			///< User name
	char Password[0x40];		///< User password
	uint32 GuiTemplate;			///< Graphical user interface template
};

////////////////////////////////////////////////////////////
/// Configuration initializer
////////////////////////////////////////////////////////////
void ConfigInitialize();

////////////////////////////////////////////////////////////
/// Configuration default seter
////////////////////////////////////////////////////////////
void ConfigSetDefault(struct Config * Configuration);

////////////////////////////////////////////////////////////
/// Configuration save data
////////////////////////////////////////////////////////////
bool ConfigSave();

////////////////////////////////////////////////////////////
/// Check if the values are correct
////////////////////////////////////////////////////////////
int32 ConfigCheckIntegrity(struct Config * Configuration);

////////////////////////////////////////////////////////////
/// Configuration getter
////////////////////////////////////////////////////////////
struct Config * ConfigGet();

////////////////////////////////////////////////////////////
/// Get values of config from an id
////////////////////////////////////////////////////////////
char * ConfigToString(char * ID);

#endif // GAME_CONFIGURATION_H
