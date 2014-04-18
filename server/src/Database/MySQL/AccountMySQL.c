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
#include <Database/Player.h>
#include <Database/Query.h>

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
			QueryGetField(Row, DB_ACCOUNT_FIELD_COUNT, QUERY_FIELD_TYPE_UINT32, &Account->Count);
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
///	Query players basic info of an account
////////////////////////////////////////////////////////////
bool DBAccountGetPlayers(struct DBAccountData * Account, Vector DBPlayerList)
{
	// todo

	void * Result = Query("SELECT * FROM `%s` WHERE account_id='%d'", DB_PLAYER_TABLE_DEFAULT, Account->Id);

	if (Result)
	{
		uint32 i;

		// Obtain player data associated to the account
		for (i = 0; i < Account->Count; i++)
		{
			void * Row = QueryGetRow(Result);

			if (Row)
			{
				// Insert empty field into list
				VectorPushBackEmpty(DBPlayerList);

				// Load player by row
				DBPlayerLoadByRow(Row, (struct DBCharacterData*)VectorBack(DBPlayerList));

				/*
				uint32 MinHP;

				// Get player id
				QueryGetField(Row, DB_PLAYER_FIELD_ID, QUERY_FIELD_TYPE_UINT32, &Account->PlayersId[i]);

				// Get player info
				QueryGetField(Row, DB_PLAYER_FIELD_NAME, QUERY_FIELD_TYPE_STR, [i].Name);
				QueryGetField(Row, DB_PLAYER_FIELD_LEVEL, QUERY_FIELD_TYPE_UINT32, &Account->Players[i].Level);
				QueryGetField(Row, DB_PLAYER_FIELD_GOLD, QUERY_FIELD_TYPE_UINT32, &Account->Players[i].Gold);
				QueryGetField(Row, DB_PLAYER_FIELD_MINHP, QUERY_FIELD_TYPE_UINT32, &MinHP);
				QueryGetField(Row, DB_PLAYER_FIELD_HEAD, QUERY_FIELD_TYPE_UINT32, &Account->Players[i].Aparence.Head);
				QueryGetField(Row, DB_PLAYER_FIELD_BODY, QUERY_FIELD_TYPE_UINT32, &Account->Players[i].Aparence.Body);
			
				Account->Players[i].Dead = (bool)(MinHP == 0);
				*/
			}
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