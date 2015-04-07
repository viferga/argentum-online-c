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
#include <Game/Chat.h>

#include <Game/Language.h>
#include <Game/User.h>
#include <Game/Application.h>

#include <Audio/SoundManager.h>

#include <Graphics/TextureRender.h>

#include <Window/Window.h>

#include <GUI/WindowManager.h>

#include <Network/Protocol.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct GuiWindow * ChatWindow;
struct GuiWidget * ChatTextBoxInput;
struct GuiWidget * ChatConsole;

////////////////////////////////////////////////////////////
/// Handle chat routines (as old Argentum behavior)
////////////////////////////////////////////////////////////
void ChatWriteRoutine()
{
	if (ChatTextBoxInput->Visible)
	{
		// Make textbox invisible
		GuiWindowShowWidget(ChatWindow, ChatTextBoxInput, false);

		if (ChatTextBoxInput->Text[0] != NULLCHAR)
		{
			// Send text
			PacketSendChatPublic(ChatTextBoxInput->Text, ChatTextBoxInput->Length);

			// Clear text
			GuiTextBoxErase(ChatTextBoxInput);
		}
	}
	else
	{
		// Clear text
		GuiTextBoxClear(ChatTextBoxInput);

		// Make textbox visible
		GuiWindowShowWidget(ChatWindow, ChatTextBoxInput, true);
	}
}

////////////////////////////////////////////////////////////
/// Initialize the chat
////////////////////////////////////////////////////////////
void ChatInitialize()
{
	// Obtain window references
	ChatWindow = GuiGetWindow("frmChat");
	
	// Obtain widget references
	ChatTextBoxInput = GuiWindowGetWidget(ChatWindow, "txtChatInput");
	ChatConsole = GuiWindowGetWidget(ChatWindow, "cnsChat");
}

////////////////////////////////////////////////////////////
/// Send input released event
////////////////////////////////////////////////////////////
void ChatInputSend_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	ChatWriteRoutine();
}

////////////////////////////////////////////////////////////
/// Chat form enter key released event
////////////////////////////////////////////////////////////
void ChatFormEnter_KeyReleased(struct KeyEvent * Key)
{
	if (Key->Code == Return)
	{
		ChatWriteRoutine();
	}
}

////////////////////////////////////////////////////////////
/// Open the chat
////////////////////////////////////////////////////////////
void ChatOpen()
{
	if (ChatWindow->hStatus == GUI_WINDOW_CLOSED)
	{
		// Open Chat
		GuiOpenWindow(ChatWindow);

	
	}
}

////////////////////////////////////////////////////////////
/// Close the chat
////////////////////////////////////////////////////////////
void ChatClose()
{
	if (ChatWindow->hStatus == GUI_WINDOW_OPENED)
	{
		// Close Chat
		GuiCloseWindow(ChatWindow);
	}
}

////////////////////////////////////////////////////////////
/// Insert text into console
////////////////////////////////////////////////////////////
void ChatAddLine(char * Text)
{
	GuiConsoleAddLine(ChatConsole, Text);
}

////////////////////////////////////////////////////////////
/// Renders the chat
////////////////////////////////////////////////////////////
void ChatRender()
{
	// nothing here
}
