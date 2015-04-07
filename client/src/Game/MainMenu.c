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
#include <Game/MainMenu.h>
#include <Game/Chat.h>
//#include <Game/InventoryMenu.h>

#include <GUI/WindowManager.h>
#include <GUI/EventHandler.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Register the main menu
////////////////////////////////////////////////////////////
void MainMenuRegister()
{
	// Chat window
	GuiEventHandlerAdd("ChatFormEnter_KeyReleased", (void*)&ChatFormEnter_KeyReleased);
	GuiEventHandlerAdd("ChatInputSend_ButtonReleased", (void*)&ChatInputSend_ButtonReleased);
}

////////////////////////////////////////////////////////////
/// Initialize the main menu
////////////////////////////////////////////////////////////
void MainMenuInitialize()
{
	ChatInitialize();
	// InventoryInitialize();
}

////////////////////////////////////////////////////////////
/// Open the main menu
////////////////////////////////////////////////////////////
void MainMenuOpen()
{
	ChatOpen();
	// InventoryOpen();

	GuiLostFocusAll();
}

////////////////////////////////////////////////////////////
/// Close the main menu
////////////////////////////////////////////////////////////
void MainMenuClose()
{
	ChatClose();
	// InventoryClose();
}

////////////////////////////////////////////////////////////
/// Update the main menu
////////////////////////////////////////////////////////////
void MainMenuUpdate(struct Event * Evt)
{
	// Update user controls
}

////////////////////////////////////////////////////////////
/// Render the main menu
////////////////////////////////////////////////////////////
void MainMenuRender()
{
	ChatRender();
}
