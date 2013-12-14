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
///	Initialize account data
////////////////////////////////////////////////////////////
void AccountInitialize(struct AccountData * Account)
{
	Account->Name[0] = Account->Password[0] = Account->Email[0] = NULLCHAR;

	Account->Banned = Account->Logged = Account->Active = false;

	Account->Count = 0;

	Account->Players = NULL;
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
///	Login an account
////////////////////////////////////////////////////////////
bool AccountLogin(struct AccountData * Account, char * Name, char * Password)
{
	// Get account from database
	if (DBAccountGetDataByName(Account, Name))
	{
		// Check
		if (!AccountCheckPassword(Account, Password))
		{
			// send packet: password error
		}

		if (Account->Count > 0)
		{
            uint32 i;

			// Initialize players
			Account->Players = (struct PlayerData*)Allocate(sizeof(struct PlayerData) * Account->Count);

			for (i = 0; i < Account->Count; i++)
			{
				PlayerInitialize(&Account->Players[i]);
			}

			// Query players (all data sure?)
			// Query("SELECT * FROM `%s` WHERE account_id='%d'", PLAYER_TABLE_DEFAULT, Account->Id);

			// todo
		}

		return true;
	}
	else
	{
		// send packet: invalid name
	}

	return false;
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
