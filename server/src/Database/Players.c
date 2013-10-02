////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Players.h>

////////////////////////////////////////////////////////////
/// Connect the player
////////////////////////////////////////////////////////////
bool PlayerLogin(struct UserData * User)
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

bool PlayerDisconnect(struct UserData * Data)
{
	// todo:

	// closes the player (not the connection), go from game mode to account mode

	return true;
}

bool PlayerExist(struct UserData * User)
{
	// todo: checks if a player exist in the database

	return true;
}

bool PlayerCheckBan(struct UserData * User)
{
	// todo: checks if a player is banned

	return true;
}

bool PlayerCreate(struct UserData * User)
{
	// todo: creates a new player and saves de values from input player (User)

	return true;
}

bool PlayerDelete(struct UserData * User)
{
	// todo: removes a player from database

	return true;
}

