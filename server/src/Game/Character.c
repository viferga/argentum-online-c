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
#include <Game/Character.h>
#include <Database/Character.h>

////////////////////////////////////////////////////////////
/// Initialize the character
////////////////////////////////////////////////////////////
void CharacterInitialize(struct CharacterData * Character, uint32 Type)
{
	
}

////////////////////////////////////////////////////////////
/// Create the character
////////////////////////////////////////////////////////////
struct CharacterData * CharacterCreate(uint32 Type)
{
	return NULL;
}

////////////////////////////////////////////////////////////
/// Destroy the character
////////////////////////////////////////////////////////////
void CharacterDestroy(struct CharacterData * Character)
{

}

////////////////////////////////////////////////////////////
/// Get size of a character
////////////////////////////////////////////////////////////
uint32 CharacterGetSize(uint32 Type)
{
	if (Type == CHARACTER_TYPE_PLAYER || Type == CHARACTER_TYPE_NPC)
	{
		return (sizeof(struct CharacterData));
	}
	else if (Type == CHARACTER_TYPE_PLAYER_DB || Type == CHARACTER_TYPE_NPC_DB)
	{
		return (sizeof(struct DBCharacterData));
	}

	return 0;
}

////////////////////////////////////////////////////////////
/// Convert gamelogic character to database character
////////////////////////////////////////////////////////////
void CharacterToDBCharacter(struct CharacterData * Character, struct DBCharacterData * DBCharacter, uint32 Type)
{
	// todo

	DBCharacter->Id = Character->Index;

	DBCharacter->Status.Head = Character->Aparence.Head;
	DBCharacter->Status.MaxCombatDefense = 0; //todo
	DBCharacter->Status.MinCombatDefense = 0; //todo
	DBCharacter->Status.MaxHit = 0; // todo
	DBCharacter->Status.MinHit = 0; //todo
	DBCharacter->Status.MaxMagicDefense = 0; //todo
	DBCharacter->Status.MinMagicDefense = 0; //todo

	if (Type == CHARACTER_TYPE_PLAYER)
	{
		DBCharacter->Attributes.Player.Id = Character->Index;
		strcpy(DBCharacter->Attributes.Player.Name, Character->Attributes.Player.Name);


		/*
	uint32	Id;
	char	Name[DB_PLAYER_NAME_MAX_SIZE];
	uint32	AccountId;
	bool	Active;
	char	Desc[DB_PLAYER_DESC_MAX_SIZE];
	bool	Ban;
	
	// Old table (todo: improve design..)
	uint32	Class;
	uint32	Gender;
	uint32	Race;
	uint32	Home;
	uint32	Head;
	uint32	Body;

	uint32	Strength;
	uint32	Agility;
	uint32	Inteligence;
	uint32	Charisma;
	uint32	Constitution;

	uint32	Level;
	uint32	Exp;
	uint32	Gold;

	uint32	Weapon;
	uint32	Shield;
	uint32	Helmet;
	uint32	Footwear;

	uint32	MaxHp,	MinHp;
	uint32	MaxSta, MinSta;
	uint32	MaxMan, MinMan;
	uint32	MaxHun, MinHun;
	uint32	MaxThi, MinThi;
		*/

		DBCharacter->Status.Level = Character->Attributes.Player.Stats.Level;
		DBCharacter->Status.Experience = Character->Attributes.Player.Stats.Exp;

		DBCharacter->Status.MaxHp = Character->Attributes.Player.Stats.Hp[PLAYER_STATS_MAX];
		DBCharacter->Status.MinHp = Character->Attributes.Player.Stats.Hp[PLAYER_STATS_MIN];
		DBCharacter->Status.MaxMana = Character->Attributes.Player.Stats.Mana[PLAYER_STATS_MAX];
		DBCharacter->Status.MinMana = Character->Attributes.Player.Stats.Mana[PLAYER_STATS_MIN];

		DBCharacter->Status.Paralized = Character->Attributes.Player.Flags.Paralized;
		DBCharacter->Status.Poisoned = Character->Attributes.Player.Flags.Poisoned;
		DBCharacter->Status.Magic = false; // to remove
		
		DBCharacter->EquipedItems.Armor = Character->Attributes.Player.Inventory.ArmorEqpIndex;
		DBCharacter->EquipedItems.Footwear = Character->Attributes.Player.Inventory.FootwearEqpIndex;
		DBCharacter->EquipedItems.Helmet = Character->Attributes.Player.Inventory.HelmetEqpIndex;
		DBCharacter->EquipedItems.Shield = Character->Attributes.Player.Inventory.ShieldEqpIndex;
		DBCharacter->EquipedItems.Weapon = Character->Attributes.Player.Inventory.WeaponEqpIndex;
	}
	else if (Type == CHARACTER_TYPE_NPC)
	{
		// todo

		/*
		DBCharacter->Attributes.Npc = Character->Attributes.Npc.Flags.Magic 
		Character->Attributes.Npc.Flags.ParalysisResistant
		Character->Attributes.Npc.Stats.Defense
		Character->Attributes.Npc.Stats.Hit
		Character->Attributes.Npc.Stats.Hp
		Character->Attributes.Npc.Stats.Level
		Character->Attributes.Npc.Stats.MagicDefense
		Character->Attributes.Npc.Stats.Paralized
		*/

	}
}

////////////////////////////////////////////////////////////
/// Convert database character to gamelogic character
////////////////////////////////////////////////////////////
void DBCharacterToCharacter(struct DBCharacterData * DBCharacter, struct CharacterData * Character, uint32 Type)
{
	// todo

	Character->Aparence.Head = DBCharacter->Status.Head;
	// x = DBCharacter->Status.MaxCombatDefense; //todo
	// x = DBCharacter->Status.MinCombatDefense; //todo
	// x = DBCharacter->Status.MaxHit; // todo
	// x = DBCharacter->Status.MinHit; //todo
	// x = DBCharacter->Status.MaxMagicDefense; //todo
	// x = DBCharacter->Status.MinMagicDefense; //todo

	if (Type == CHARACTER_TYPE_PLAYER)
	{
		Character->Index = DBCharacter->Attributes.Player.Id;
		strcpy(Character->Attributes.Player.Name, DBCharacter->Attributes.Player.Name);

		Character->Attributes.Player.Stats.Level = DBCharacter->Status.Level;
		Character->Attributes.Player.Stats.Exp = DBCharacter->Status.Experience;
		Character->Attributes.Player.Stats.Gold = DBCharacter->Attributes.Player.Gold;

		Character->Attributes.Player.Stats.Hp[PLAYER_STATS_MAX] = DBCharacter->Status.MaxHp;
		Character->Attributes.Player.Stats.Hp[PLAYER_STATS_MIN] = DBCharacter->Status.MinHp;
		Character->Attributes.Player.Stats.Mana[PLAYER_STATS_MAX] = DBCharacter->Status.MaxMana;
		Character->Attributes.Player.Stats.Mana[PLAYER_STATS_MIN] = DBCharacter->Status.MinMana;

		Character->Attributes.Player.Flags.Paralized = DBCharacter->Status.Paralized;
		Character->Attributes.Player.Flags.Poisoned = DBCharacter->Status.Poisoned;
		Character->Attributes.Player.Flags.Dead = (DBCharacter->Status.MinHp == 0);
		// DBCharacter->Status.Magic; // to remove
		
		Character->Attributes.Player.Inventory.ArmorEqpIndex = DBCharacter->EquipedItems.Armor;
		Character->Attributes.Player.Inventory.FootwearEqpIndex = DBCharacter->EquipedItems.Footwear;
		Character->Attributes.Player.Inventory.HelmetEqpIndex = DBCharacter->EquipedItems.Helmet;
		Character->Attributes.Player.Inventory.ShieldEqpIndex = DBCharacter->EquipedItems.Shield;
		Character->Attributes.Player.Inventory.WeaponEqpIndex = DBCharacter->EquipedItems.Weapon;
	}
	else if (Type == CHARACTER_TYPE_NPC)
	{
		// todo

		/*
		Character->Attributes.Npc.Flags.Magic = DBCharacter->Attributes.Npc 
		Character->Attributes.Npc.Flags.ParalysisResistant
		Character->Attributes.Npc.Stats.Defense
		Character->Attributes.Npc.Stats.Hit
		Character->Attributes.Npc.Stats.Hp
		Character->Attributes.Npc.Stats.Level
		Character->Attributes.Npc.Stats.MagicDefense
		Character->Attributes.Npc.Stats.Paralized
		*/

	}
}
