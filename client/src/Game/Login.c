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
#include <Network/Protocol.h>

#include <Game/Login.h>
#include <Game/User.h>
#include <Game/Application.h>

#include <Audio/SoundManager.h>

#include <Graphics/TextureRender.h>

#include <Window/Window.h>

#include <Gui/WindowManager.h>

#include <System/Timer.h>
#include <System/Error.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define LOGIN_SOUND_THEME				"data/audio/1.ogg"

//struct GuiWindow * LoginWindow, * AccountWindow;
//struct GuiWidget * PasswordTextBox, * UserTextBox, * AccountList;

////////////////////////////////////////////////////////////
/// Connect button released event
////////////////////////////////////////////////////////////
void LoginConnect_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	// todo
	// Copy the data
	//strcpy(UserGetData()->Name, UserTextBox->Text);
	//strcpy(UserGetData()->Password, PasswordTextBox->Text);

	// Login
	//ProtocolConnect(); // Show in render "Connecting..."

	// debug
	GameSetStatus(GAME_ACCOUNT);
	GuiOpenWindow(GuiGetWindow("frmAccMain"));
}

////////////////////////////////////////////////////////////
/// Exit button released event
////////////////////////////////////////////////////////////
void LoginExit_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	// Exit
	GameSetStatus(GAME_DESTROY);
}

////////////////////////////////////////////////////////////
/// Initialize the login
////////////////////////////////////////////////////////////
bool LoginOpen()
{
	// Play sound
	SoundBufferPlay(LOGIN_SOUND_THEME, false, 0, 0, 0);
	GuiOpenWindow(GuiGetWindow("frmAccLogin"));
	return true;
}

////////////////////////////////////////////////////////////
/// Renders the logo of the game
////////////////////////////////////////////////////////////
void LoginRenderLogo()
{
	TextureRenderGrh(LOGIN_GRH_LOGO,
					(WindowWidth / 2) - (IndexGetGrh(LOGIN_GRH_LOGO)->PixelWidth / 2),
					(100 - (IndexGetGrh(LOGIN_GRH_LOGO)->PixelHeight / 2)));
}

////////////////////////////////////////////////////////////
/// Close the login
////////////////////////////////////////////////////////////
void LoginClose()
{
	// Stop sound
	SoundBufferStopByFile(LOGIN_SOUND_THEME);

	// Close the window
	GuiCloseWindow(GuiGetWindow("frmAccLogin"));
}

////////////////////////////////////////////////////////////
/// Connect button released event
////////////////////////////////////////////////////////////
void AccountConnect_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	// todo
	/*
	// Login the player
	struct PacketPlayer PlayerStruct = {{0}};;

	// PlayerStruct.Index = (int8)AccountList->Attributes.List.ItemSelected;

	if (PlayerStruct.Index < 0)
	{
		// Show alert

		return;
	}

	// Send packet
	ProtocolSendData(NETWORK_TYPE_LOGIN, NETWORK_CODE_PLAYER, &PlayerStruct, sizeof(struct PacketPlayer));
	*/
}

////////////////////////////////////////////////////////////
/// Exit button released event
////////////////////////////////////////////////////////////
void AccountExit_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	// Exit
	GuiCloseWindow(GuiGetWindow("frmAccMain"));
	// ProtocolDisconnect();
	GameSetStatus(GAME_LOGIN);
}


////////////////////////////////////////////////////////////
/// Initialize the account
////////////////////////////////////////////////////////////
void AccountOpen()
{
	/*if (GuiWindowStatus(AccountWindow) == GUI_WINDOW_NOTLOADED)
	{
		uint32 i;
		struct GuiWidget * ConnectButton, * ExitButton;

		AccountWindow = GuiWindowCreate();

		ConnectButton = GuiButtonCreate(80, 200, 8, "Login");
		//ConnectButton->ButtonReleased = AccountConnect_ButtonReleased;

		ExitButton = GuiButtonCreate(250, 200, 8, "Exit");
		//ExitButton->ButtonReleased = AccountExit_ButtonReleased;

		GuiWindowAddWidget(AccountWindow, GuiFormCreate(GUI_FORM_STYLE_2, GUI_FORM_CENTERED, GUI_FORM_CENTERED, 450, 250, 8, NULL));
		GuiWindowAddWidget(AccountWindow, ConnectButton);
		GuiWindowAddWidget(AccountWindow, ExitButton);

		AccountList = GuiListCreate(20, 20, 200, 160, 8);

		for (i = 0; i < UserGetData()->PlayersSize; i++)
		{
			GuiListAddItem(&AccountList->Attributes.List, &UserGetData()->Players[i].Name[0]);
		}

		GuiWindowAddWidget(AccountWindow, AccountList);
	}

	GuiOpenWindow(AccountWindow);*/
}

////////////////////////////////////////////////////////////
/// Close the account
////////////////////////////////////////////////////////////
void AccountClose()
{
	// Close the window
	GuiCloseWindow(GuiGetWindow("frmAccMain"));
}
