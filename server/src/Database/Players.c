////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Players.h>

////////////////////////////////////////////////////////////
/// Initialize the player
////////////////////////////////////////////////////////////
void PlayerInitialize(struct PlayerData * Player)
{
	Player->Name[0]		= NULLCHAR;
	Player->Desc[0]		= NULLCHAR;
	Player->Active		= false;

	// todo ...
}

////////////////////////////////////////////////////////////
/// Connect the player
////////////////////////////////////////////////////////////
bool PlayerLogin(struct PlayerData * Player)
{
	// todo:

	// check if player exist
	//		send error report

	// check if player is banned
	//		send error report

	// check if is already logged in
	//		send error report

	// ask to the database about player information
	//		create the user / assing fetch data
	//	or (on error)
	//		send error report

	return true;
}

bool PlayerDisconnect(struct PlayerData * Player)
{
	// todo:

	// closes the player (not the connection), go from game mode to account mode

	return true;
}

bool PlayerExist(struct PlayerData * Player)
{
	// todo: checks if a player exist in the database

	return true;
}

bool PlayerCheckBan(struct PlayerData * Player)
{
	// todo: checks if a player is banned

	return true;
}

bool PlayerCreate(struct PlayerData * Player)
{
	// todo: creates a new player and saves de values from input player (User)

	return true;
}

bool PlayerDelete(struct PlayerData * Player)
{
	// todo: removes a player from database

	return true;
}

