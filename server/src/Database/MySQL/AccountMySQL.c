/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//	Copyright (C) 2009-2015 Vicente Eduardo Ferrer García (vic798@gmail.com)
//
//	A cross-platform mmorpg which keeps the original essence of
//	Argentum Online as combats, magics, guilds, although it has new
//	implementations as 3D graphics engine, new gameplay,
//	and a better performance, among others.
//
//	GNU Affero General Public License 3.0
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
//
//	Apache 2.0
//
//  Licensed under the Apache License, Version 2.0 (the "License");
//  you may not use this file except in compliance with the License.
//  You may obtain a copy of the License at
//  
//      http://www.apache.org/licenses/LICENSE-2.0
//  
//  Unless required by applicable law or agreed to in writing, software
//  distributed under the License is distributed on an "AS IS" BASIS,
//  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//  See the License for the specific language governing permissions and
//  limitations under the License.
/////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <DataBase/Account.h>
#include <Game/Account.h>
#include <DataBase/Player.h>
#include <DataBase/Query.h>

////////////////////////////////////////////////////////////
///	Check if the account exist in the database
////////////////////////////////////////////////////////////
bool DBAccountExist(struct DBAccountData * Account)
{
	void * Result = Query("SELECT id FROM `%s` WHERE name='%s'", DB_ACCOUNT_TABLE_DEFAULT, Account->Name);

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
bool DBAccountGetDataByName(struct DBAccountData * Account, char * Name)
{	
	void * Result = Query("SELECT * FROM `%s` WHERE name='%s'", DB_ACCOUNT_TABLE_DEFAULT, Name);

	if (Result)
	{
		void * Row = QueryGetRow(Result);

		if (Row)
		{
			// Get account data
			QueryGetField(Row, DB_ACCOUNT_FIELD_ID, QUERY_FIELD_TYPE_UINT32, &Account->Id);
			QueryGetField(Row, DB_ACCOUNT_FIELD_NAME, QUERY_FIELD_TYPE_STR, Account->Name);
			QueryGetField(Row, DB_ACCOUNT_FIELD_PASSWORD, QUERY_FIELD_TYPE_STR, Account->Password);
			QueryGetField(Row, DB_ACCOUNT_FIELD_EMAIL, QUERY_FIELD_TYPE_STR, Account->Email);
			QueryGetField(Row, DB_ACCOUNT_FIELD_IP, QUERY_FIELD_TYPE_STR, Account->Ip);
			QueryGetField(Row, DB_ACCOUNT_FIELD_BAN, QUERY_FIELD_TYPE_BOOL, &Account->Banned);
			QueryGetField(Row, DB_ACCOUNT_FIELD_ONLINE, QUERY_FIELD_TYPE_BOOL, &Account->Online);
			QueryGetField(Row, DB_ACCOUNT_FIELD_ACTIVE, QUERY_FIELD_TYPE_BOOL, &Account->Active);
			QueryGetField(Row, DB_ACCOUNT_FIELD_CODEACTIVE, QUERY_FIELD_TYPE_STR, Account->CodeActive);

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
bool DBAccountSetLogged(struct DBAccountData * Account, bool Logged)
{
	// Make the query to database
    void * Result = Query("UPDATE `%s` SET online='%d' WHERE id='%d'", DB_ACCOUNT_TABLE_DEFAULT, Logged, Account->Id);

	// Release query and return the result
    if (Result)
	{
		QueryRelease(Result);

		return true;
	}
	else
	{
		QueryRelease(Result);

		return false;
	}
}


////////////////////////////////////////////////////////////
///	Get logged field from account
////////////////////////////////////////////////////////////
bool DBAccountCheckLogged(struct DBAccountData * Account, bool * Logged)
{
    void * Result = Query("SELECT * FROM `%s` WHERE id='%d'", DB_ACCOUNT_TABLE_DEFAULT, Account->Id);

    if (Result)
    {
		// Get the row selected
        void * Row = QueryGetRow(Result);

        if (Row)
        {
			// Get value and release the query
            QueryGetField(Row, DB_ACCOUNT_FIELD_ONLINE, QUERY_FIELD_TYPE_BOOL, Logged);
            
			QueryRelease(Result);

            return true;
        }
    }

	// Release the query
	QueryRelease(Result);

	// Set logged flag to false
	*Logged = false;

	return false;
}

////////////////////////////////////////////////////////////
///	Count the number of players associated to account
////////////////////////////////////////////////////////////
uint32 DBAccountGetPlayersSize(struct DBAccountData * Account)
{
	void * Result = Query("SELECT COUNT(*) FROM `%s` WHERE account_id='%d'", DB_PLAYER_TABLE_DEFAULT, Account->Id);

	if (Result)
	{
		void * Row = QueryGetRow(Result);

		if (Row)
		{
			uint32 Count;

			QueryGetField(Row, 0, QUERY_FIELD_TYPE_UINT32, &Count);

			QueryRelease(Result);

			return Count;
		}
	}

	QueryRelease(Result);

	return 0;
}

////////////////////////////////////////////////////////////
///	Query players basic info of an account
////////////////////////////////////////////////////////////
bool DBAccountGetPlayers(struct DBAccountData * Account, Vector DBPlayerList)
{
	void * Result = Query("SELECT * FROM `%s` WHERE account_id='%d'", DB_PLAYER_TABLE_DEFAULT, Account->Id);

	if (Result)
	{
		void * Row = QueryGetRow(Result);

		while (Row != NULL)
		{
			struct DBCharacterData * DBCharacter;

			// Insert empty field into list
			VectorPushBackEmpty(DBPlayerList);

			DBCharacter = (struct DBCharacterData*)VectorBack(DBPlayerList);

			// Initialize database object
			DBCharacterInitialize(DBCharacter);

			// Load player by row
			DBPlayerLoadByRow(Row, DBCharacter);

			// Go to next row
			Row = QueryGetRow(Result);
		}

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

////////////////////////////////////////////////////////////
///	Convert database account to gamelogic account
////////////////////////////////////////////////////////////
void DBAccountToAccount(struct DBAccountData * DBAccount, struct AccountData * Account)
{
	Account->Id			= DBAccount->Id;
	Account->Banned		= DBAccount->Banned;
	Account->Logged		= DBAccount->Online;
	Account->Active		= DBAccount->Active;

	strcpy(Account->Name, DBAccount->Name);
	strcpy(Account->Password, DBAccount->Password);
	strcpy(Account->Email, DBAccount->Email);

	Account->PlayerLogged = ACCOUNT_PLAYER_NO_LOGGED;
	Account->PlayersReference = VectorNew(sizeof(uinteger));
}
