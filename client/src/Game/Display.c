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
#include <Game/Display.h>
#include <Graphics/Font.h>
#include <System/Timer.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define ELAPSED_TIME_UPDATE_INTERVAL	300.0f

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Timer	TimerData;			///< Timer
uint32			FrameCounter;		///< Frames per second counter
char			DisplayText[32];	///< Char pointer to display text

////////////////////////////////////////////////////////////
/// Initialize user display info
////////////////////////////////////////////////////////////
void DisplayInitialize()
{
	// Reset timer
	TimerReset(&TimerData);

	FrameCounter = 0;

	DisplayText[0] = NULLCHAR;
}

////////////////////////////////////////////////////////////
/// Render user display info
////////////////////////////////////////////////////////////
void DisplayUpdate()
{
	float ElapsedTime = TimerGetTime(&TimerData);

	// Update
	FrameCounter++;

	if (ElapsedTime > ELAPSED_TIME_UPDATE_INTERVAL)
	{
		// Format string
		sprintf(DisplayText, "FPS: %f - Elapsed Time: %f", (float)(FrameCounter * 1000.0f) / ElapsedTime, ElapsedTime);

		// Reset frame counter
		FrameCounter = 0;

		// Restart timer
		TimerReset(&TimerData);
	}

	// Render
	FontRenderText(5, 5, DisplayText);
}
