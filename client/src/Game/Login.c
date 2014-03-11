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

#include <Game/Language.h>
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

struct GuiWindow * LoginWindow, * AccountWindow;
struct GuiWidget * UserTextBox, * PasswordTextBox, * AccountList;
struct GuiWidget * LevelLabel, * GoldLabel, * DeadLabel, * ModelRenderImage;


////////////////////////////////////////////////////////////
/// Initialize the login
////////////////////////////////////////////////////////////
void LoginInitialize()
{
	// Obtain window references
	LoginWindow = GuiGetWindow("frmAccLogin");
	AccountWindow = GuiGetWindow("frmAccMain");

	// Obtain widget references
	UserTextBox = GuiWindowGetWidget(LoginWindow, "txtUser");
	PasswordTextBox = GuiWindowGetWidget(LoginWindow, "txtPassword");
	AccountList = GuiWindowGetWidget(AccountWindow, "lstPlayers");

	LevelLabel = GuiWindowGetWidget(AccountWindow, "lblLevel");
	GoldLabel = GuiWindowGetWidget(AccountWindow, "lblGold");
	DeadLabel = GuiWindowGetWidget(AccountWindow, "lblDead");

	// todo:
	ModelRenderImage = GuiWindowGetWidget(AccountWindow, "lstDemoModelRender");
}

////////////////////////////////////////////////////////////
/// Connect button released event
////////////////////////////////////////////////////////////
void LoginConnect_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	// Copy the data
	strcpy(UserGetData()->Account.Name, UserTextBox->Text);
	strcpy(UserGetData()->Account.Password, PasswordTextBox->Text);

	// Login
	ProtocolConnect(); // Show in render "Connecting..."
}

////////////////////////////////////////////////////////////
/// Exit button released event
////////////////////////////////////////////////////////////
void LoginExit_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	// Close login panel
	LoginClose();
}

////////////////////////////////////////////////////////////
/// Open the login
////////////////////////////////////////////////////////////
void LoginOpen()
{
	if (LoginWindow->hStatus == GUI_WINDOW_CLOSED)
	{
		// Play sound
		SoundBufferPlay(LOGIN_SOUND_THEME, false, 0, 0, 0);

		// Open login
		GuiOpenWindow(LoginWindow);
	}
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
	if (LoginWindow->hStatus == GUI_WINDOW_OPENED)
	{
		// Stop sound
		SoundBufferStopByFile(LOGIN_SOUND_THEME);

		// Close the window
		GuiCloseWindow(LoginWindow);

		// Exit
		GameSetStatus(GAME_DESTROY);
	}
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

	// debug (this should be in ack packet)
	if (AccountWindow->hStatus == GUI_WINDOW_OPENED)
	{
		// Close the window
		GuiCloseWindow(AccountWindow);

		GameSetStatus(GAME_RUN);
	}
}

////////////////////////////////////////////////////////////
/// Exit button released event
////////////////////////////////////////////////////////////
void AccountExit_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	// Close account panel
	AccountClose();
}

////////////////////////////////////////////////////////////
/// Player list on selected item change event
////////////////////////////////////////////////////////////
void ListPlayers_ButtonReleased(struct MouseButtonEvent * ButtonEvent)
{
	char LevelText[0x20], GoldText[0x80], DeadText[0x10];
	int32 ItemSelected = AccountList->Attributes.List.ItemSelected;

	if (ItemSelected >= 0)
	{
		sprintf(LevelText, "%d", UserGetData()->Account.Players[ItemSelected].Level);
		sprintf(GoldText, "%d", UserGetData()->Account.Players[ItemSelected].Gold);
		strcpy(DeadText, UserGetData()->Account.Players[ItemSelected].Dead ? LanguageMessage(MSG_YES) : LanguageMessage(MSG_NO));

		GuiLabelChangeCaption(LevelLabel, LevelText);
		GuiLabelChangeCaption(GoldLabel, GoldText);
		GuiLabelChangeCaption(DeadLabel, DeadText);
	}
}

////////////////////////////////////////////////////////////
/// Initialize the account
////////////////////////////////////////////////////////////
void AccountOpen()
{
	if (AccountWindow->hStatus == GUI_WINDOW_CLOSED)
	{
		uint32 i;

		// Close login
		GuiOpenWindow(LoginWindow);

		// Open account main
		GuiOpenWindow(AccountWindow);

		// Fill information into account list
		for (i = 0; i < UserGetData()->Account.Count; i++)
		{
			GuiListAddItem(&AccountList->Attributes.List, &UserGetData()->Account.Players[i].Name[0]);
		}

		// Select the first item
		GuiListSetItemSelectedById(AccountList, 0);

		// Change status
		GameSetStatus(GAME_ACCOUNT);
	}
}

////////////////////////////////////////////////////////////
/// Renders the logo of the game
////////////////////////////////////////////////////////////
void AccountRenderLogo()
{
	TextureRenderGrh(LOGIN_GRH_LOGO,
					(WindowWidth / 2) - (IndexGetGrh(LOGIN_GRH_LOGO)->PixelWidth / 2),
					(100 - (IndexGetGrh(LOGIN_GRH_LOGO)->PixelHeight / 2)));
}

////////////////////////////////////////////////////////////
/// Close the account
////////////////////////////////////////////////////////////
void AccountClose()
{
	// debug (this should be in ack packet)
	if (AccountWindow->hStatus == GUI_WINDOW_OPENED)
	{
		// Close the window
		GuiCloseWindow(AccountWindow);

		// Close socket connection
		ProtocolDisconnect();
		
		// Go back to login panel
		GameSetStatus(GAME_LOGIN);
	}
}
