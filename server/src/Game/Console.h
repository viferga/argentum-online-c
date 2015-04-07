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

#ifndef CORE_CONSOLE_H
#define CORE_CONSOLE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <DataType/String/Parser.h>
#include <System/IOHelper.h>
#include <System/Thread.h>
#include <System/Mutex.h>
#include <Game/Application.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define COMMAND_LIST_PATH				"data/cmd.dat"
#define CONSOLE_BUFFER_SIZE				0xFF
#define CONSOLE_COMMAND_ARG_SIZE		0x0A
#define CONSOLE_COMMAND_SIZE			0x04
#define CONSOLE_ERROR					-1

#define CONSOLE_CMD_HELP				0x00
#define CONSOLE_CMD_TIME				0x01
#define CONSOLE_CMD_CREDITS				0x02
#define CONSOLE_CMD_EXIT				0x03

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct CommandData	///< Command data struct
{
	char 	Data[CONSOLE_BUFFER_SIZE];
	int32	Index;
	char *	Arguments[CONSOLE_COMMAND_ARG_SIZE][CONSOLE_BUFFER_SIZE];
};

static struct CommandData CommandList[CONSOLE_COMMAND_SIZE];

////////////////////////////////////////////////////////////
// Initialize command console
////////////////////////////////////////////////////////////
bool ConsoleInitialize();

////////////////////////////////////////////////////////////
// Command console method
////////////////////////////////////////////////////////////
void ConsoleRoutine();

////////////////////////////////////////////////////////////
// Destroy command console
////////////////////////////////////////////////////////////
void ConsoleDestroy();

#endif // CORE_CONSOLE_H
