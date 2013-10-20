#ifndef GAME_CHARACTER_H
#define GAME_CHARACTER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Database/Player.h>
#include <Database/Npc.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define CHARACTER_TYPE_PLAYER		0x00
#define CHARACTER_TYPE_NPC			0x01

#define CHARACTER_ALGIN_NEUTRAL		0x00
#define CHARACTER_ALGIN_CRIMINAL	0x01
#define CHARACTER_ALGIN_CIVIL		0x02

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct CharacterAparence
{
	uint32 Head;
	uint32 Body;

	uint32 Helmet;
	uint32 Weapon;
	uint32 Shield;

	uint32 Footwear;
};

struct Character
{
	uint32						Algin;
	struct CharacterAparence	Aparence;
	uint32						Type;

	union
	{
		struct PlayerData		Player;
		struct NpcData			Npc;
	}							Attributes;
};



#endif // GAME_CHARACTER_H
