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

#ifndef NETWORK_PROTOCOL_H
#define NETWORK_PROTOCOL_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <System/Error.h>
#include <System/Mutex.h>
#include <System/Thread.h>
#include <Network/Socket.h>
#include <Database/Account.h>
#include <Database/Player.h>
#include <Database/Npc.h>
#include <Game/Character.h>

////////////////////////////////////////////////////////////
// Protocol parser definitions
////////////////////////////////////////////////////////////
#define PARSER_WAITING_PREAMBLE				0x00
#define PARSER_WAITING_TYPE					0x01
#define PARSER_WAITING_CODE					0x02
#define PARSER_WAITING_LENGTH				0x03
#define PARSER_WAITING_CLENGTH				0x04
#define PARSER_WAITING_DATA					0x05

////////////////////////////////////////////////////////////
// Protocol data definitions
////////////////////////////////////////////////////////////
#define NETWORK_MAX_LENGTH					0xFD
#define NETWORK_PREAMBLE					0x73

////////////////////////////////////////////////////////////
// Protocol packet definitions
////////////////////////////////////////////////////////////
#define NETWORK_TYPE_ERROR					0x00	///< Error packet (0)
#	define NETWORK_CODE_ERR_TYPE_INVALID	0x00		///< Generic invalid type error
#	define NETWORK_CODE_ERR_CODE_INVALID	0x01		///< Generic invalid code error

#	define NETWORK_CODE_ERR_REQ_INVALID		0x02		///< Request (User Login Error)

#	define NETWORK_CODE_ERR_ACC_INVALID		0x03		///< Account (Account Login Error)
#	define NETWORK_CODE_ERR_ACC_LOGGED		0x04
#	define NETWORK_CODE_ERR_ACC_BAN			0x05
#	define NETWORK_CODE_ERR_ACC_PASSW		0x07

#	define NETWORK_CODE_ERR_PLY_INVALID		0x08		///< Player (Player Login Error)
#	define NETWORK_CODE_ERR_PLY_LOGGED		0x09
#	define NETWORK_CODE_ERR_PLY_BAN			0x10
#	define NETWORK_CODE_ERR_PLY_NOT_EXIT	0x11		///< Player (Player Logout Error)

#define NETWORK_TYPE_LOGIN					0x01	///< Login packet (1) - (todo: convert to centralized login)
#	define NETWORK_CODE_LIN_REQUEST			0x00		///< Request (check client integrity)
#	define NETWORK_CODE_LIN_ACCOUNT			0x01		///< Account Login
#	define NETWORK_CODE_LIN_PLAYER			0x02		///< Player Login (send all world data)

#define NETWORK_TYPE_LOGOUT					0x02	///< Logout packet (2)
#	define NETWORK_CODE_LOUT_PLAYER			0x00		///< Player Logout
#	define NETWORK_CODE_LOUT_ACCOUNT		0x01		///< Account Logout

#define NETWORK_TYPE_WALK					0x03	///< Walk packet (3)
#	define NETWORK_CODE_WLK_TODO			0x01		///<

#define NETWORK_TYPE_TALK					0x04	///< Talk packet (4) - (todo: convert to udp)
#	define NETWORK_CODE_TLK_PUBLIC			0x00		///< Talk to public (area)
#	define NETWORK_CODE_TLK_PLAYER			0x01		///< Talk to player (private player)
#	define NETWORK_CODE_TLK_CLAN			0x02		///< Talk to clan (private clan)
#	define NETWORK_CODE_TLK_BROADCAST		0x03		///< Talk to all (console broadcast)
#	define NETWORK_CODE_TLK_GMS				0x04		///< Talk to GMs only (private GMs)

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct PacketLoginRequest
{
    uint8 MD5[0x10];
	
	struct
	{
		uint8 Major, Minor, Revision;
	} Version;
};

struct PacketLoginAccount
{
    char Account[ACCOUNT_NAME_SIZE];
    char Password[ACCOUNT_PASS_SIZE];
};

// todo:

// two functions, one for get basic data
//				  another to login with all data

//	get basic data in account login

//	get complet data in player login

// move PacketLoginAccPlyInfo to AccountPlayerInfo


struct PacketLoginAccPlyInfo
{
	char						Name[PLAYER_NAME_MAX_SIZE];
	uint16						Level;
	uint32						Gold;
	bool						Dead;
	struct CharacterAparence	Aparence;
};

struct PacketLoginAccountAck
{
	uint32 Count;
	struct PacketLoginAccPlyInfo * Players;
};

struct PacketLoginPlayer
{
	uint8 Index;
};

struct PacketLoginPlayerAck
{
	uint32 todo;
};

union PacketData
{
	struct PacketLoginRequest	Request;
    struct PacketLoginAccount	Login;
	struct PacketLoginPlayer	Player;
    char 						Buffer[NETWORK_MAX_LENGTH];
};

struct ConnectionData
{
    int32	Parser;					///< Parser state
    uint8	Type;					///< Packet type
	uint8	Code;					///< Packet type code
    uint8 	PacketLength;			///< Packet data length
	uint8	CurrentLength;			///< Current lenght data
	union	PacketData Packet;		///< Packet data
	struct	SocketData Socket;		///< Socket data
};

////////////////////////////////////////////////////////////
/// Protocol initializer
////////////////////////////////////////////////////////////
bool ProtocolInitialize(uint16 Port);

////////////////////////////////////////////////////////////
/// Protocol destroyer
////////////////////////////////////////////////////////////
bool ProtocolDestroy();

////////////////////////////////////////////////////////////
/// Socket listener proc
////////////////////////////////////////////////////////////
void ProtocolListener();

////////////////////////////////////////////////////////////
/// Parser procediment
////////////////////////////////////////////////////////////
bool ProtocolParser(struct UserData * User, uint8 * Data, int32 DataSize);

////////////////////////////////////////////////////////////
/// Incoming user data manager procediment
////////////////////////////////////////////////////////////
bool ProtocolHandleUser(struct UserData * User);

////////////////////////////////////////////////////////////
/// Protocol send error
////////////////////////////////////////////////////////////
void ProtocolSendError(struct UserData * User, uint32 Code);

////////////////////////////////////////////////////////////
/// Protocol send data procediment
///
/// param User : User pointer
/// param Type : Protocol type ID
/// param Code : Protocol type code ID
/// param Data : Data to send
/// param Size : Size of data
////////////////////////////////////////////////////////////
void ProtocolSendData(struct UserData * User, uint8 Type, uint8 Code, void * Data, int8 Size);

#endif // NETWORK_PROTOCOL_H
