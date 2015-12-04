/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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
#include <Game/Movement.h>
#include <Game/Character.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define MOVEMENT_FORWARD_SPEED	120.0f
#define MOVEMENT_HEADING_SPEED	120.0f
#define MOVEMENT_HEIGHT_SPEED	12.0f
#define MOVEMENT_ROLLING_SPEED	280.0f

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Get next movement from input and previous movement
////////////////////////////////////////////////////////////
uint32 CharacterMove(uint32 Previous, uint8 Key, bool Pressed)
{
	// Status Not
	if (CharacterMovementIs(Previous, MoveNot))
	{
		if (Pressed)
		{
			if (Key == MOVEMENT_KEY_LEFT)
			{
				return MoveLeft;
			}
			else if (Key == MOVEMENT_KEY_DOWN)
			{
				return MoveDown;
			}
			else if (Key == MOVEMENT_KEY_RIGHT)
			{
				return MoveRight;
			}
			else if (Key == MOVEMENT_KEY_UP)
			{
				return MoveUp;
			}
			else if (Key == MOVEMENT_KEY_NEAR)
			{
				return MoveNear;
			}
			else if (Key == MOVEMENT_KEY_FAR)
			{
				return MoveFar;
			}
		}

		return MoveInvalid;
	}

	// Status Up
	if (CharacterMovementIs(Previous, MoveUp))
	{
		if (Pressed)
		{
			if (Key == MOVEMENT_KEY_LEFT)
			{
				return MoveUpLeft;
			}
			else if (Key == MOVEMENT_KEY_RIGHT)
			{
				return MoveUpRight;
			}
		}
		else
		{
			if (Key == MOVEMENT_KEY_UP)
			{
				return MoveNot;
			}
		}

		return MoveInvalid;
	}

	// Status Right
	if (CharacterMovementIs(Previous, MoveRight))
	{
		if (Pressed)
		{
			if (Key == MOVEMENT_KEY_UP)
			{
				return MoveUpRight;
			}
			else if (Key == MOVEMENT_KEY_DOWN)
			{
				return MoveDownRight;
			}
		}
		else
		{
			if (Key == MOVEMENT_KEY_RIGHT)
			{
				return MoveNot;
			}
		}

		return MoveInvalid;
	}

	// Status Down
	if (CharacterMovementIs(Previous, MoveDown))
	{
		if (Pressed)
		{
			if (Key == MOVEMENT_KEY_RIGHT)
			{
				return MoveDownRight;
			}
			else if (Key == MOVEMENT_KEY_LEFT)
			{
				return MoveDownLeft;
			}
		}
		else
		{
			if (Key == MOVEMENT_KEY_DOWN)
			{
				return MoveNot;
			}
		}

		return MoveInvalid;
	}

	// Status Left
	if (CharacterMovementIs(Previous, MoveLeft))
	{
		if (Pressed)
		{
			if (Key == MOVEMENT_KEY_UP)
			{
				return MoveUpLeft;
			}
			else if (Key == MOVEMENT_KEY_DOWN)
			{
				return MoveDownLeft;
			}
		}
		else
		{
			if (Key == MOVEMENT_KEY_LEFT)
			{
				return MoveNot;
			}
		}

		return MoveInvalid;
	}

	// Status Up Left
	if (CharacterMovementIs(Previous, MoveUpLeft))
	{
		if (!Pressed)
		{
			if (Key == MOVEMENT_KEY_LEFT)
			{
				return MoveUp;
			}
			else if (Key == MOVEMENT_KEY_UP)
			{
				return MoveLeft;
			}
		}

		return MoveInvalid;
	}

	// Status Up Right
	if (CharacterMovementIs(Previous, MoveUpRight))
	{
		if (!Pressed)
		{
			if (Key == MOVEMENT_KEY_RIGHT)
			{
				return MoveUp;
			}
			else if (Key == MOVEMENT_KEY_UP)
			{
				return MoveRight;
			}
		}

		return MoveInvalid;
	}

	// Status Down Right
	if (CharacterMovementIs(Previous, MoveDownRight))
	{
		if (!Pressed)
		{
			if (Key == MOVEMENT_KEY_RIGHT)
			{
				return MoveDown;
			}
			else if (Key == MOVEMENT_KEY_DOWN)
			{
				return MoveRight;
			}
		}

		return MoveInvalid;
	}

	// Status Down Left
	if (CharacterMovementIs(Previous, MoveDownLeft))
	{
		if (!Pressed)
		{
			if (Key == MOVEMENT_KEY_LEFT)
			{
				return MoveDown;
			}
			else if (Key == MOVEMENT_KEY_DOWN)
			{
				return MoveLeft;
			}
		}

		return MoveInvalid;
	}

    // Status Near
	if (CharacterMovementIs(Previous, MoveNear))
	{
	    if (Key == MOVEMENT_KEY_NEAR)
        {
            if (Pressed)
            {
                return MoveNear;
            }
            else
            {
                return MoveNot;
            }
        }

		return MoveInvalid;
	}

    // Status Far
	if (CharacterMovementIs(Previous, MoveFar))
	{
	    if (Key == MOVEMENT_KEY_FAR)
        {
            if (Pressed)
            {
                return MoveFar;
            }
            else
            {
                return MoveNot;
            }
        }

		return MoveInvalid;
	}

	return MoveInvalid;
}

////////////////////////////////////////////////////////////
/// Obtain entity spatial properties from movement type
////////////////////////////////////////////////////////////
void CharacterMoveApply(uint32 Status, struct Vector3f * Velocity,
						struct Vector3f * Orientation, struct Vector3f * Rotation)
{
	float ForwardSpeed, HeadingSpeed, HeightSpeed;
	float Heading, Pitch;

	ForwardSpeed = HeadingSpeed = HeightSpeed = 0.0f;
	Heading = Pitch = 0.0f;

	if (!CharacterMovementIs(Status, MoveNot))
	{
		// Apply speed
		if (CharacterMovementCheck(Status, MoveUp))
		{
			ForwardSpeed = -MOVEMENT_FORWARD_SPEED;
		}

		if (CharacterMovementCheck(Status, MoveRight))
		{
			HeadingSpeed = -MOVEMENT_HEADING_SPEED;
		}

		if (CharacterMovementCheck(Status, MoveDown))
		{
			ForwardSpeed = MOVEMENT_FORWARD_SPEED;
		}

		if (CharacterMovementCheck(Status, MoveLeft))
		{
			HeadingSpeed = MOVEMENT_HEADING_SPEED;
		}

		if (CharacterMovementCheck(Status, MoveNear))
		{
			HeightSpeed = MOVEMENT_HEIGHT_SPEED;
		}

		if (CharacterMovementCheck(Status, MoveFar))
		{
			HeightSpeed = -MOVEMENT_HEIGHT_SPEED;
		}

		// Apply orientation

		// ..
		// if / else if / else if (height directions begining by diagonals)



		// Pitch = -MOVEMENT_ROLLING_SPEED;
		// Pitch = MOVEMENT_ROLLING_SPEED;
	}

	Vector3fSet(Velocity, HeadingSpeed, ForwardSpeed, HeightSpeed);
	Vector3fSet(Orientation, 0.0f, 0.0f, 0.0f);
	Vector3fSet(Rotation, 0.0f, Pitch, 0.0f);
}

