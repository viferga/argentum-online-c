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
#include <Database/Account.h>
#include <System/Memory/General.h>
#include <string.h> // strcmp

////////////////////////////////////////////////////////////
///	Initialize account player info data
////////////////////////////////////////////////////////////
void AccountPlayerInfoInitialize(struct AccountPlayerInfo * PlayerInfo)
{
	PlayerInfo->Name[0] = NULLCHAR;
	PlayerInfo->Level = 0;
	PlayerInfo->Gold = 0;
	PlayerInfo->Dead = false;
	PlayerInfo->Aparence.Head = PlayerInfo->Aparence.Body = PlayerInfo->Aparence.Footwear = 0;
}

////////////////////////////////////////////////////////////
///	Initialize account data
////////////////////////////////////////////////////////////
void AccountInitialize(struct AccountData * Account)
{
	uint32 i;

	Account->Name[0] = Account->Password[0] = Account->Email[0] = NULLCHAR;

	Account->Banned = Account->Logged = Account->Active = false;

	Account->Count = 0;

	for (i = 0; i < ACCOUNT_PLAYER_MAX_SIZE; i++)
	{
		AccountPlayerInfoInitialize(&Account->Players[i]);
	}

	Account->PlayerLogged = ACCOUNT_PLAYER_NO_LOGGED;
}

////////////////////////////////////////////////////////////
///	Check if the password is correct
////////////////////////////////////////////////////////////
bool AccountCheckPassword(struct AccountData * Account, char * Password)
{
	return (strcmp(Account->Password, Password) != 0);
}

////////////////////////////////////////////////////////////
///	Check if the email is correct
////////////////////////////////////////////////////////////
bool AccountCheckEmail(struct AccountData * Account, char * Email)
{
	return (strcmp(Account->Email, Email) != 0);
}

////////////////////////////////////////////////////////////
///	Check if account is banned
////////////////////////////////////////////////////////////
bool AccountCheckBan(struct AccountData * Account)
{
	return (Account->Banned == true);
}

////////////////////////////////////////////////////////////
///	Check if account is logged
////////////////////////////////////////////////////////////
bool AccountCheckLogged(struct AccountData * Account)
{
	return (Account->Logged == true);
}

////////////////////////////////////////////////////////////
///	Login an account
////////////////////////////////////////////////////////////
uint32 AccountLogin(struct AccountData * Account, char * Name, char * Password)
{
	// Get account from database
	if (DBAccountGetDataByName(Account, Name))
	{
		// Check password
		if (!AccountCheckPassword(Account, Password))
		{
			return ACCOUNT_LOGIN_ERROR_PASSWORD;
		}

		// Check ban
		if (AccountCheckBan(Account))
		{
			return ACCOUNT_LOGIN_ERROR_BAN;
		}

		// Check if it is logged
		if (AccountCheckLogged(Account))
		{
			return ACCOUNT_LOGIN_ERROR_LOGGED;
		}

		// Update basic player data
		if (Account->Count > 0)
		{
			DBAccountGetPlayersInfo(Account);
		}

		return ACCOUNT_LOGIN_ERROR_NONE;
	}

	// Invalid account name
	return ACCOUNT_LOGIN_ERROR_NAME;
}

////////////////////////////////////////////////////////////
/// Get player info list of an account
////////////////////////////////////////////////////////////
void AccountGetPlayersInfo(struct AccountData * Account, struct AccountPlayerInfo * PlayerList, uint32 * Count)
{
	uint32 i;

	*Count = Account->Count;

	for (i = 0; i < Account->Count; i++)
	{
		// PlayerInfoCopy(&PlayerList[i], &Account->Players[i]);
	}
}


////////////////////////////////////////////////////////////
///	Logout a player of an account
////////////////////////////////////////////////////////////
uint32 AccountPlayerLogout(struct AccountData * Account)
{

}

////////////////////////////////////////////////////////////
///	Login a player of an account
////////////////////////////////////////////////////////////
uint32 AccountPlayerLogin(struct AccountData * Account, uint32 Index)
{
	uint32 Result;

	if (Account->PlayerLogged > ACCOUNT_PLAYER_NO_LOGGED)
	{
		return PLAYER_LOGIN_ERROR_LOGGED;
	}
	else if (Index > ACCOUNT_PLAYER_NO_LOGGED && Index < Account->Count)
	{
		// Result = PlayerLogin(&Account->Player[Index]);

		if (Result == PLAYER_LOGIN_ERROR_NONE)
		{
			// Set the current player
			Account->PlayerLogged = Index;

			// Update all information of this player from db
			//DBPlayerGetDataById(

			return PLAYER_LOGIN_ERROR_NONE;
		}
		else
		{
			Account->PlayerLogged = ACCOUNT_PLAYER_NO_LOGGED;

			return Result;
		}
	}
	else
	{
		return PLAYER_LOGIN_ERROR_INVALID;
	}
}

////////////////////////////////////////////////////////////
///	Save an account
////////////////////////////////////////////////////////////
bool AccountExit(struct AccountData * Account)
{
	Account->Logged = false;

	// Check the password (for integrity)
	//if (AccountCheckPassword(Account))
	//{
		// Save the user ip
		// ..

		// Send packet
		// ProtocolSendData(

	//	return true;
	//}

	// Ban this account!
	//AccountSetBan(Account, true);

	// Send the error
	// ProtocolSendError(User, PROTOCOL_ERROR_ACC_EXIT);

	return false;
}
