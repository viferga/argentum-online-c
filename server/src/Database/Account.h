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

#ifndef DATABASE_ACCOUNT_H
#define DATABASE_ACCOUNT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Query.h>
#include <Database/Player.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define	ACCOUNT_TABLE_DEFAULT	"account"
#define ACCOUNT_NAME_SIZE		0x40
#define ACCOUNT_PASS_SIZE		0x40
#define ACCOUNT_MAIL_SIZE		0xFF

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct AccountData 
{
	uint32				Id;								///< Account id
	char				Name[ACCOUNT_NAME_SIZE];		///< Account name
	char				Password[ACCOUNT_PASS_SIZE];	///< Account password
	char				Email[ACCOUNT_MAIL_SIZE];		///< Account email
	bool				Banned;							///< Account ban status
	bool				Logged;							///< Check if account is logged in
	bool				Active;							///< Check if account is activated
	uint32				Count;							///< Players count
	struct PlayerData *	Players;						///< Players associated to the user
};

////////////////////////////////////////////////////////////
///	Initialize account data
////////////////////////////////////////////////////////////
void AccountInitialize(struct AccountData * Account);

////////////////////////////////////////////////////////////
///	Check if the account exist in the database
////////////////////////////////////////////////////////////
bool AccountExist(struct AccountData * Account);

////////////////////////////////////////////////////////////
///	Check if the password is correct
////////////////////////////////////////////////////////////
bool AccountCheckPassword(struct AccountData * Account, char * Password);

////////////////////////////////////////////////////////////
///	Check if the email is correct
////////////////////////////////////////////////////////////
bool AccountCheckEmail(struct AccountData * Account, char * Email);

////////////////////////////////////////////////////////////
///	Login account
////////////////////////////////////////////////////////////
bool AccountLogin(struct AccountData * Account, char * Name);

////////////////////////////////////////////////////////////
///	Save an account
////////////////////////////////////////////////////////////
bool AccountExit(struct AccountData * Account);

#endif // DATABASE_ACCOUNT_H