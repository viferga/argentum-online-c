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
#include <Game/AccountDef.h>
#include <Window/Window.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define CONFIG_DEFAULT_PATH			"data/config"
#define CONFIG_ERROR_INVALID		0xFFFFFFFF
#define CONFIG_FLAG_LANGUAGE		0x00000001 << 0x00
#define CONFIG_FLAG_WINDOW_MODE		0x00000001 << 0x01
#define CONFIG_FLAG_WINDOW_BPP		0x00000001 << 0x02
#define CONFIG_FLAG_WINDOW_VSYNC	0x00000001 << 0x03
#define CONFIG_FLAG_NAME			0x00000001 << 0x04
#define CONFIG_FLAG_PASSWORD		0x00000001 << 0x05
#define CONFIG_FLAG_TEMPLATE		0x00000001 << 0x06

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ConfigData
{
	uint32		Language;							///< (Spanish, English)
	enum Style	WindowStyle;						///< (NonStyle, Fullscreen)
	uint32		BitsPerPixel;						///< (16, 24, 32)
	bool		Vsync;								///< (enabled, disabled)
	char		Name[ACCOUNT_NAME_MAX_SIZE];		///< User name
	char		Password[ACCOUNT_PASS_MAX_SIZE];	///< User password
	uint32		GuiTemplate;						///< Graphical user interface template
};

////////////////////////////////////////////////////////////
/// Configuration initializer
////////////////////////////////////////////////////////////
void ConfigInitialize();

////////////////////////////////////////////////////////////
/// Configuration default seter
////////////////////////////////////////////////////////////
void ConfigSetDefault(struct ConfigData * Config);

////////////////////////////////////////////////////////////
/// Configuration save data
////////////////////////////////////////////////////////////
bool ConfigSave();

////////////////////////////////////////////////////////////
/// Check if the values are correct
////////////////////////////////////////////////////////////
uint32 ConfigCheckIntegrity(struct ConfigData * Config);

////////////////////////////////////////////////////////////
/// Configuration getter
////////////////////////////////////////////////////////////
struct ConfigData * ConfigGet();

////////////////////////////////////////////////////////////
/// Get values of config from an id
////////////////////////////////////////////////////////////
char * ConfigToString(char * Id);

#endif // GAME_CONFIGURATION_H
