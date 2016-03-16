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
#include <DataBase/StoredProcedure.h>

#include <System/IOHelper.h> // todo: remove this

////////////////////////////////////////////////////////////
///	Get an account stored procedure
////////////////////////////////////////////////////////////
struct StoredProcedureType * AccountStoredProcedureGet(enum AccountStoredProcedureId StoredProcedureId)
{
    if (StoredProcedureId < ACCOUNT_STORED_PROCEDURE_SIZE)
    {
        static struct StoredProcedureType StoredProcedureArray[ACCOUNT_STORED_PROCEDURE_SIZE] = {{0}};

        return &StoredProcedureArray[StoredProcedureId];
    }

    return NULL;
}

////////////////////////////////////////////////////////////
/// DBAccountExist stored procedure callback
////////////////////////////////////////////////////////////
void DBAccountExistFetchCallback(struct StoredProcedureArgumentBuilder * BuilderList, uinteger Size)
{
    if (BuilderList && Size > UINTEGER_SUFFIX(0))
    {
        uinteger Result;

        for (Result = 0; Result < Size; ++Result)
        {
            int64 AccountId;

            StoredProcedureArgumentList Arguments = BuilderList[Result].Arguments;

            // Retreive result set
            StoredProcedureArgumentGetBuildValue(Arguments,
                                                 (STORED_PROCEDURE_LONG_LONG, AccountId)
                                                );

            printf("Account ID -> %ld\n", AccountId);
        }
    }
}


////////////////////////////////////////////////////////////
///	Initialize all account stored procedures
////////////////////////////////////////////////////////////
bool AccountStoredProcedureInitialize()
{
    if(!StoredProcedureInitialize(AccountStoredProcedureGet(ACCOUNT_STORED_PROCEDURE_EXISTS), "AccountExists", 1, &DBAccountExistFetchCallback))
    {
        MessageError("AccountStoredProcedure", "Error initializing the procedure: %s", "AccountExist");
        return false;
    }

    printf("Account stored procedures initialized.\n");

    return true;
}

////////////////////////////////////////////////////////////
///	Release all account stored procedures
////////////////////////////////////////////////////////////
void AccountStoredProcedureRelease()
{
    uinteger Procedure;

    // Release all the account stored procedures
    for (Procedure = 0; Procedure < ACCOUNT_STORED_PROCEDURE_SIZE; ++Procedure)
    {
        StoredProcedureRelease(AccountStoredProcedureGet(Procedure));
    }
}

////////////////////////////////////////////////////////////
///	Check if the account exists in the database
////////////////////////////////////////////////////////////
bool DBAccountExist(struct DBAccountData * Account)
{
    //char AccountName[15]; // Uncomment this if you dont reach the call correctly...

    int64 AccountId = 1;

    StoredProcedurePrototypeBind(AccountStoredProcedureGet(ACCOUNT_STORED_PROCEDURE_EXISTS),
                                 (STORED_PROCEDURE_LONG_LONG, &AccountId));


    // Make the call
    if (StoredProcedureCall(AccountStoredProcedureGet(ACCOUNT_STORED_PROCEDURE_EXISTS)))
    {
        printf("Stored procedure called successfully %ld \n", AccountId);
        return true;
    }

    return false;
}

////////////////////////////////////////////////////////////
///	Get data from account
////////////////////////////////////////////////////////////
bool DBAccountGetDataByName(struct DBAccountData * Account, char * Name)
{
    QueryResultType Result;

    if (Query(&Result, "SELECT * FROM `%s` WHERE name='%s'", DB_ACCOUNT_TABLE_DEFAULT, Name))
    {
        QueryRowType Row = QueryGetRow(Result);

        if (Row)
        {
            // Get account data
            QueryGetField(Row, DB_ACCOUNT_FIELD_ID, QUERY_FIELD_TYPE_UINT32, &Account->Id);
            QueryGetField(Row, DB_ACCOUNT_FIELD_NAME, QUERY_FIELD_TYPE_STR, Account->Name);
            QueryGetField(Row, DB_ACCOUNT_FIELD_PASSWORD, QUERY_FIELD_TYPE_STR, Account->Password);
            QueryGetField(Row, DB_ACCOUNT_FIELD_EMAIL, QUERY_FIELD_TYPE_STR, Account->Email);
            QueryGetField(Row, DB_ACCOUNT_FIELD_ONLINE, QUERY_FIELD_TYPE_BOOL, &Account->Online);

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
    QueryResultType Result;

    // Make the query to database
    if (Query(&Result, "UPDATE `%s` SET online='%d' WHERE id='%d'", DB_ACCOUNT_TABLE_DEFAULT, Logged, Account->Id))
    {
        // Release query and return the result
        QueryRelease(Result);

        return true;
    }

    return false;
}

////////////////////////////////////////////////////////////
///	Get logged field from account
////////////////////////////////////////////////////////////
bool DBAccountCheckLogged(struct DBAccountData * Account, bool * Logged)
{
    QueryResultType Result;

    if (Query(&Result, "SELECT * FROM `%s` WHERE id='%d'", DB_ACCOUNT_TABLE_DEFAULT, Account->Id))
    {
        // Get the row selected
        QueryRowType Row = QueryGetRow(Result);

        if (Row)
        {
            // Get value and release the query
            QueryGetField(Row, DB_ACCOUNT_FIELD_ONLINE, QUERY_FIELD_TYPE_BOOL, Logged);

            // Release the query
            QueryRelease(Result);

            return true;
        }

        // Release the query
        QueryRelease(Result);
    }

    // Set logged flag to false
    *Logged = false;

    return false;
}

////////////////////////////////////////////////////////////
///	Count the number of players associated to account
////////////////////////////////////////////////////////////
uinteger DBAccountGetPlayersSize(struct DBAccountData * Account)
{
    QueryResultType Result;

    uinteger PlayerSize = UINT32_SUFFIX(0);

    if (Query(&Result, "SELECT COUNT(*) FROM `%s` WHERE account_id='%d'", DB_PLAYER_TABLE_DEFAULT, Account->Id))
    {
        QueryRowType Row = QueryGetRow(Result);

        if (Row)
        {
            uint32 Count;

            // Get player size
            QueryGetField(Row, 0, QUERY_FIELD_TYPE_UINT32, &Count);

            // Set size
            PlayerSize = Count;
        }

        // Release query result
        QueryRelease(Result);
    }

    return PlayerSize;
}

////////////////////////////////////////////////////////////
///	Query players basic info of an account
////////////////////////////////////////////////////////////
bool DBAccountGetPlayers(struct DBAccountData * Account, Vector DBPlayerList)
{
    QueryResultType Result;

    if (Query(&Result, "SELECT * FROM `%s` WHERE account_id='%d'", DB_PLAYER_TABLE_DEFAULT, Account->Id))
    {
        QueryRowType Row = QueryGetRow(Result);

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

    return false;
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
