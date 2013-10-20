////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Connector.h>
#include <Database/MySQL.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define CONNECTOR_DEFAULT_FLAGS		CLIENT_MULTI_STATEMENTS

////////////////////////////////////////////////////////////
/// Report an error in connector
////////////////////////////////////////////////////////////
bool ConnectorCriticalError(struct DataBase * DB)
{
	MessageError("Connector Error", "MySQL error %d: %s\n",
				 mysql_errno((MYSQL*)DB->Connection),
				 mysql_error((MYSQL*)DB->Connection));

	ConnectorDestroy(DB);
	
	return DATABASE_ERROR;
}

////////////////////////////////////////////////////////////
/// Create a connector
////////////////////////////////////////////////////////////
struct DataBase * ConnectorCreate(char * Server, char * User, char * Password, char * Database, uint32 Port)
{
	struct DataBase * DB = (struct DataBase*)Allocate(sizeof(struct DataBase));

	if (DB)
	{
		strcpy(DB->Server, Server);
		strcpy(DB->User, User);
		strcpy(DB->Password, Password);
		strcpy(DB->Database, Database);
		DB->Port = Port;

		return DB;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Connect from MySQL database
////////////////////////////////////////////////////////////
bool ConnectorInitialize(struct DataBase * DB)
{
	if (DB)
	{
		// Initialize connection
		DB->Connection = (void*)mysql_init(NULL);

		if (DB->Connection != NULL)
		{
			// Connect to server
			if (mysql_real_connect((MYSQL*)DB->Connection, DB->Server, DB->User, DB->Password,
									DB->Database, DB->Port, NULL, CONNECTOR_DEFAULT_FLAGS) != NULL)
			{
				// Set our database as default
				if (!mysql_select_db(DB->Connection, DB->Database))
				{
					return DATABASE_SUCCESS;
				}
			}
		}

		return ConnectorCriticalError(DB);
	}

	return DATABASE_ERROR;
}

////////////////////////////////////////////////////////////
/// Reconnect from MySQL database
////////////////////////////////////////////////////////////
bool ConnectorReset(struct DataBase * DB)
{
	if (DB)
	{
		// If not connected, just initialize connector
		if (!DB->Connection)
		{
			return ConnectorInitialize(DB);
		}
		
		// Close connection
		mysql_close((MYSQL*)DB->Connection);

		// Connect to server
		if (mysql_real_connect((MYSQL*)DB->Connection, DB->Server, DB->User, DB->Password,
								DB->Database, DB->Port, NULL, CONNECTOR_DEFAULT_FLAGS) != NULL)
		{
			// Set our database as default
			if (!mysql_select_db(DB->Connection, DB->Database))
			{
				return DATABASE_SUCCESS;
			}
		}

		return ConnectorCriticalError(DB);
	}

	return DATABASE_ERROR;
}

////////////////////////////////////////////////////////////
/// Disconnect from MySQL database
////////////////////////////////////////////////////////////
bool ConnectorDestroy(struct DataBase * DB)
{
	if (DB)
	{
		mysql_close((MYSQL*)DB->Connection);

		DB->Connection = NULL;

		Deallocate(DB);

		return DATABASE_SUCCESS;
	}

	MessageError("Connector Error", "Error when server tried to destroy the connector - (%s / %s / %s / %d)",
				 DB->Server, DB->User, DB->Database, DB->Port);

	return DATABASE_ERROR;
}
