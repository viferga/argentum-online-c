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

#ifndef GAME_ACCOUNT_H
#define GAME_ACCOUNT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Character.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define ACCOUNT_PLAYER_NO_LOGGED		-1
#define ACCOUNT_NAME_MAX_SIZE			0x40
#define ACCOUNT_PASS_MAX_SIZE			0x40
#define ACCOUNT_MAIL_MAX_SIZE			0xFF
#define ACCOUNT_PLAYER_MAX_SIZE			0x06

#define ACCOUNT_LOG_IN_ERROR_NONE		0x00
#define ACCOUNT_LOG_IN_ERROR_LOGGED		0x01
#define ACCOUNT_LOG_IN_ERROR_BAN		0x02
#define ACCOUNT_LOG_IN_ERROR_PASSWORD	0x03
#define ACCOUNT_LOG_IN_ERROR_NAME		0x04

#define	ACCOUNT_LOG_OUT_ERROR_NONE		0x00
#define ACCOUNT_LOG_OUT_ERROR_NOT_EXIT	0x01

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct AccountPlayerInfo
{
	char							Name[PLAYER_NAME_MAX_SIZE];
	uint16							Level;
	uint32							Gold;
	bool							Dead;

	struct PlayerAparenceInfo
	{
		uint32 Head;
		uint32 Body;
		uint32 Footwear;
	}								Aparence;

};

struct AccountData 
{
	uint32						Id;									///< Account id
	char						Name[ACCOUNT_NAME_MAX_SIZE];		///< Account name
	char						Password[ACCOUNT_PASS_MAX_SIZE];	///< Account password
	char						Email[ACCOUNT_MAIL_MAX_SIZE];		///< Account email
	bool						Banned;								///< Account ban status
	bool						Logged;								///< Check if account is logged in
	bool						Active;								///< Check if account is activated
	int32						PlayerLogged;						///< Current player logged in
	uint32						Count;								///< Players count
	struct AccountPlayerInfo	Players[ACCOUNT_PLAYER_MAX_SIZE];	///< Players associated to the user
};

////////////////////////////////////////////////////////////
///	Initialize account data
////////////////////////////////////////////////////////////
void AccountInitialize(struct AccountData * Account);

////////////////////////////////////////////////////////////
///	Check if the password is correct
////////////////////////////////////////////////////////////
bool AccountCheckPassword(struct AccountData * Account, char * Password);

////////////////////////////////////////////////////////////
///	Check if the email is correct
////////////////////////////////////////////////////////////
bool AccountCheckEmail(struct AccountData * Account, char * Email);

////////////////////////////////////////////////////////////
///	Check if account is banned
////////////////////////////////////////////////////////////
bool AccountCheckBan(struct AccountData * Account);

////////////////////////////////////////////////////////////
///	Check if account is logged
////////////////////////////////////////////////////////////
bool AccountCheckLogged(struct AccountData * Account);

////////////////////////////////////////////////////////////
///	Login account
////////////////////////////////////////////////////////////
uint32 AccountLogin(struct AccountData * Account, char * Name, char * Password);

////////////////////////////////////////////////////////////
///	Logout an account
////////////////////////////////////////////////////////////
bool AccountLogout(struct AccountData * Account);

////////////////////////////////////////////////////////////
///	Login a player of an account
////////////////////////////////////////////////////////////
uint32 AccountPlayerLogin(struct AccountData * Account, uint32 Index);

////////////////////////////////////////////////////////////
///	Logout a player of an account
////////////////////////////////////////////////////////////
uint32 AccountPlayerLogout(struct AccountData * Account);

#endif // GAME_ACCOUNT_H
