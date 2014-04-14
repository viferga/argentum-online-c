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
#include <Game/Account.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define	DB_ACCOUNT_TABLE_DEFAULT	"account"

#define DB_ACCOUNT_FIELD_ID				0x00
#define DB_ACCOUNT_FIELD_NAME			0x01
#define DB_ACCOUNT_FIELD_PASSWORD		0x02
#define DB_ACCOUNT_FIELD_EMAIL			0x03
#define DB_ACCOUNT_FIELD_COUNT			0x04
#define DB_ACCOUNT_FIELD_IP				0x05
#define DB_ACCOUNT_FIELD_BAN			0x06
#define DB_ACCOUNT_FIELD_ONLINE			0x07
#define DB_ACCOUNT_FIELD_ACTIVE			0x08
#define DB_ACCOUNT_FIELD_CODEACTIVE		0x09

////////////////////////////////////////////////////////////
///	Check if the account exist in the database
////////////////////////////////////////////////////////////
bool DBAccountExist(struct AccountData * Account);

////////////////////////////////////////////////////////////
///	Get data from account
////////////////////////////////////////////////////////////
bool DBAccountGetDataByName(struct AccountData * Account, char * Name);

////////////////////////////////////////////////////////////
///	Set logged field from account
////////////////////////////////////////////////////////////
bool DBAccountSetLogged(struct AccountData * Account, bool Logged);

////////////////////////////////////////////////////////////
///	Get logged field from account
////////////////////////////////////////////////////////////
bool DBAccountCheckLogged(struct AccountData * Account, bool * Logged);

////////////////////////////////////////////////////////////
///	Query players basic info of an account
////////////////////////////////////////////////////////////
bool DBAccountGetPlayersInfo(struct AccountData * Account);

#endif // DATABASE_ACCOUNT_H