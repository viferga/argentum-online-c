////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Accounts.h>
#include <string.h>

////////////////////////////////////////////////////////////
///	Initialize account data
////////////////////////////////////////////////////////////
void AccountInitialize(struct AccountData * Account)
{
	uint32 i;

	Account->Name[0] = Account->Password[0] = NULLCHAR;

	for (i = 0; i < ACCOUNT_PLAYERS_SIZE; i++)
	{
		PlayerInitialize(&Account->Players[i]);
	}
}

////////////////////////////////////////////////////////////
///	Check if the account exist in the database
////////////////////////////////////////////////////////////
bool AccountExist(struct AccountData * Account)
{
	return (Query("SELECT id FROM `%s` WHERE name='%s'", ACCOUNT_TABLE_DEFAULT, Account->Name) != NULL);
}

////////////////////////////////////////////////////////////
///	Check if the password is correct
////////////////////////////////////////////////////////////
bool AccountCheckPassword(struct AccountData * Account)
{
	return (Query("SELECT password FROM `%s` WHERE name='%s' AND password='%s'",
			   ACCOUNT_TABLE_DEFAULT, Account->Name, Account->Password) != NULL);
}

////////////////////////////////////////////////////////////
///	Check if the email is correct
////////////////////////////////////////////////////////////
bool AccountCheckEmail(struct AccountData * Account, char * Email)
{
	return (Query("SELECT email FROM `%s` WHERE name='%s' AND email='%s'",
			   ACCOUNT_TABLE_DEFAULT, Account->Name, Email) != NULL);
}

////////////////////////////////////////////////////////////
///	Check if the account is banned
////////////////////////////////////////////////////////////
bool AccountCheckBan(struct AccountData * Account)
{
	return (Query("SELECT ban FROM `%s` WHERE name='%s'",
			   ACCOUNT_TABLE_DEFAULT, Account->Name) != NULL);
}

////////////////////////////////////////////////////////////
/// Ban an account
////////////////////////////////////////////////////////////
bool AccountSetBan(struct AccountData * Account, bool Ban)
{
	return (Query("UPDATE `%s` SET ban='%c' WHERE name='%s'",
			   ACCOUNT_TABLE_DEFAULT, Ban, Account->Name) != NULL);
}

////////////////////////////////////////////////////////////
///	Login an account
////////////////////////////////////////////////////////////
bool AccountLogin(struct AccountData * Account, char * Name, char * Password)
{
	// Get the data
	strcpy(Account->Name, Name);
	strcpy(Account->Password, Password);

	// Check the password
	if (AccountCheckPassword(Account))
	{
		// Check the ban
		if (AccountCheckBan(Account))
		{
			uint32 i;

			// Get accounts
			for (i = 0; i < ACCOUNT_PLAYERS_SIZE; i++)
			{
				// Execute the query and get the data (just extract the name / id of each player)
				QueryGet(Account->Players[i].Name, Query("SELECT `player%d` FROM `%s` WHERE name='%s'", i, ACCOUNT_TABLE_DEFAULT, Account->Name));
			}

			Account->Logged = true;

			return true;
		}
	}

	Account->Logged = false;

	return false;
}

////////////////////////////////////////////////////////////
///	Save an account
////////////////////////////////////////////////////////////
bool AccountExit(struct AccountData * Account)
{
	Account->Logged = false;

	// Check the password (for integrity)
	if (AccountCheckPassword(Account))
	{
		// Save the user ip
		// ..

		// Send packet
		// ProtocolSendData(

		return true;
	}

	// Ban this account!
	AccountSetBan(Account, true);

	// Send the error
	// ProtocolSendError(User, PROTOCOL_ERROR_ACC_EXIT);

	return false;
}
