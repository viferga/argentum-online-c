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
#include <Game/User.h>
#include <Game/Login.h>
#include <Game/Movement.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct User	UserData;	///< User global data

////////////////////////////////////////////////////////////
/// User initialize
////////////////////////////////////////////////////////////
void UserReset()
{
	// todo

	//UserGetData()->Logged = false;
	//UserGetData()->PlayersSize = 0;
}


////////////////////////////////////////////////////////////
/// User destroy
////////////////////////////////////////////////////////////
void UserDestroy()
{
	// TO DO: deallocate mutex (multithread)
	// ...
}

////////////////////////////////////////////////////////////
/// Return user global data
////////////////////////////////////////////////////////////
struct User * UserGetData()
{
	return &UserData;
}

////////////////////////////////////////////////////////////
/// Open the login panel
////////////////////////////////////////////////////////////
void UserLoginOpen()
{

}

////////////////////////////////////////////////////////////
/// Open the account panel
////////////////////////////////////////////////////////////
void UserAccountOpen()
{
	// Update account state
	// GameSetStatus(GAME_ACCOUNT);

	// Show accounts
	AccountOpen();
}

////////////////////////////////////////////////////////////
/// Move the character of user
////////////////////////////////////////////////////////////
bool UserCharacterMove(struct User * UserData, uint8 Key, bool Pressed)
{
	uint32 NextMovement = CharacterMove(UserData->Character->Movement, Key, Pressed);

	if (NextMovement != MoveInvalid)
	{
		// Apply movement
		if (NextMovement != UserData->Character->Movement)
		{
			// todo:

			//SceneManagerMove(Self)
			//{
				// CharacterMoveApply(NextMovement, , , );

				// Update forward with elapsed time

				// Clip position to terrain

				// Apply movement to user entity
			//}

			return true;
		}
	}

	return false;
}