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
#include <Database/Query.h>

////////////////////////////////////////////////////////////
///	Check if the account exist in the database
////////////////////////////////////////////////////////////
bool DBAccountExist(struct AccountData * Account)
{
	void * Result = Query("SELECT id FROM `%s` WHERE name='%s'", ACCOUNT_TABLE_DEFAULT, Account->Name);

	if (Result)
	{
		// Release the query
		QueryRelease(Result);

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
///	Get data from account
////////////////////////////////////////////////////////////
bool DBAccountGetDataByName(struct AccountData * Account, char * Name)
{	
	void * Result = Query("SELECT * FROM `%s` WHERE name='%s'", ACCOUNT_TABLE_DEFAULT, Name);

	if (Result)
	{
		void * Row = QueryGetRow(Result);

		if (Row)
		{
			// Get account data (ip[5] and codeactive[9] avoided)
			QueryGetField(Row, 0, QUERY_FIELD_TYPE_UINT32, &Account->Id);
			QueryGetField(Row, 1, QUERY_FIELD_TYPE_STR, Account->Name);
			QueryGetField(Row, 2, QUERY_FIELD_TYPE_STR, Account->Password);
			QueryGetField(Row, 3, QUERY_FIELD_TYPE_STR, Account->Email);
			QueryGetField(Row, 4, QUERY_FIELD_TYPE_UINT32, &Account->Count);
			QueryGetField(Row, 6, QUERY_FIELD_TYPE_BOOL, &Account->Banned);
			QueryGetField(Row, 7, QUERY_FIELD_TYPE_BOOL, &Account->Logged);
			QueryGetField(Row, 8, QUERY_FIELD_TYPE_BOOL, &Account->Active);

			// Release query
			QueryRelease(Result);

			return true;
		}
		else
		{
			// Release query
			QueryRelease(Result);

			return false;
		}

	}

	return false;
}

////////////////////////////////////////////////////////////
///	Set logged field from account
////////////////////////////////////////////////////////////
bool DBAccountSetLogged(struct AccountData * Account, bool Logged)
{
	// todo: modify the field logged by a mysql query

	return false;
}


////////////////////////////////////////////////////////////
///	Get logged field from account
////////////////////////////////////////////////////////////
bool DBAccountCheckLogged(struct AccountData * Account, bool * Logged)
{
	// todo

	*Logged = false;

	return false;
}

////////////////////////////////////////////////////////////
///	Query players basic info of an account
////////////////////////////////////////////////////////////
bool DBAccountGetPlayersInfo(struct AccountData * Account)
{
	// Query players (all data sure?)
	// todo
	// Query("SELECT * FROM `%s` WHERE account_id='%d'", PLAYER_TABLE_DEFAULT, Account->Id);

	return false;
}