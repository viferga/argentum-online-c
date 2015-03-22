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
#include <Game/Input.h>
#include <Game/Movement.h>
#include <Game/User.h>
#include <Network/Protocol.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Update user input keys
////////////////////////////////////////////////////////////
uint32 InputUpdateKey(bool * Pressed)
{
	uint32 Key = MOVEMENT_KEY_NONE;

	// Pressed
	if (KeyboardOnKeyPressed(W) || KeyboardOnKeyPressed(Up))
	{
		Key = MOVEMENT_KEY_UP;
		*Pressed = true;
	}

	if (KeyboardOnKeyPressed(D) || KeyboardOnKeyPressed(Right))
	{
		Key = MOVEMENT_KEY_RIGHT;
		*Pressed = true;
	}

	if (KeyboardOnKeyPressed(S) || KeyboardOnKeyPressed(Down))
	{
		Key = MOVEMENT_KEY_DOWN;
		*Pressed = true;
	}

	if (KeyboardOnKeyPressed(A) || KeyboardOnKeyPressed(Left))
	{
		Key = MOVEMENT_KEY_LEFT;
		*Pressed = true;
	}

	// Released
	if (KeyboardOnKeyReleased(W) || KeyboardOnKeyReleased(Up))
	{
		Key = MOVEMENT_KEY_UP;
		*Pressed = false;
	}

	if (KeyboardOnKeyReleased(D) || KeyboardOnKeyReleased(Right))
	{
		Key = MOVEMENT_KEY_RIGHT;
		*Pressed = false;
	}

	if (KeyboardOnKeyReleased(S) || KeyboardOnKeyReleased(Down))
	{
		Key = MOVEMENT_KEY_DOWN;
		*Pressed = false;
	}

	if (KeyboardOnKeyReleased(A) || KeyboardOnKeyReleased(Left))
	{
		Key = MOVEMENT_KEY_LEFT;
		*Pressed = false;
	}

	return Key;
}

////////////////////////////////////////////////////////////
/// Update movement from user input
////////////////////////////////////////////////////////////
bool InputUpdateMovement()
{

	struct UserType *	User = UserGetData();
	bool				Pressed;
	uint32				Key = InputUpdateKey(&Pressed);
	bool				Updated;

	// Update and send movement if need
	//if (Key != MOVEMENT_KEY_NONE || (Key == MOVEMENT_KEY_NONE && User->Character.Movement != MoveNot))
	//{
		if (UserCharacterMove(User, Key, Pressed, &Updated))
		{
			if (Updated)
			{
				// Send to the server
				PacketSendMovementWalk(Key, Pressed);
			}

			return true;
		}

		//return true;
	//}

	return false;
}
