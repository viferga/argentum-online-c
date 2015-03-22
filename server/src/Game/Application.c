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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Application.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
Mutex	AppMutex;		///< Application mutex
bool	AppRun;			///< Application switch

////////////////////////////////////////////////////////////
/// Initialize the application
////////////////////////////////////////////////////////////
bool ApplicationInitialize()
{
	// Initialize mutex
	MutexInitialize(&AppMutex);

	// Start it
	AppSetRun(false);

	// Platform Initialize
	#if PLATFORM_TYPE == PLATFORM_MACOS
		InitializeWorkingDirectory(); // Specific in MacOS
	#endif

	// Initialize database
	if (!DataBaseInitialize())
		return false;

	// Initialize timer manager (1ms of interval by default)
	if (!TimerManagerInitialize(1.0f))
		return false;

	// Initialize users
	if (!UsersInitialize())
		return false;

	// Initialize protocol
	if (!ProtocolInitialize(NETWORK_CONNECTION_PORT))
		return false;

	// Initialize console
	if (!ConsoleInitialize())
		return false;

	// Initialize players
	PlayerManagerInitialize();

	// Run it
	AppSetRun(true);

	return true;
}

////////////////////////////////////////////////////////////
/// Run the application
////////////////////////////////////////////////////////////
void ApplicationRun()
{
	while (AppRun)
	{

		#if (COMPILE_TYPE == DEBUG_MODE)
			SystemSleep(10.0f);
		#endif
	}
}

////////////////////////////////////////////////////////////
/// Destroy the application
////////////////////////////////////////////////////////////
bool ApplicationDestroy()
{
	// Destroy players
	PlayerManagerDestroy();

	// Destroy console
	ConsoleDestroy();

	// Destroy protocol
	ProtocolDestroy();

	// Destroy users
	if (!UsersDestroy())
		return false;

	// Destroy timer manager
	TimerManagerDestroy();

	// Destroy database
	if (!DataBaseDestroy())
		return false;

	// Destroy mutex
	MutexDestroy(&AppMutex);

	return true;
}

////////////////////////////////////////////////////////////
/// Set the state of the application
////////////////////////////////////////////////////////////
void AppSetRun(bool value)
{
	MutexLock(&AppMutex);

	AppRun = value;

	MutexUnlock(&AppMutex);
}
