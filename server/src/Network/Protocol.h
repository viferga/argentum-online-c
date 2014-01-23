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

#include <Game/Account.h>
#include <Game/Character.h>
#include <Game/Player.h>
#include <Game/Npc.h>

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
#	define NETWORK_CODE_ERR_ACC_NOT_EXIT	0x08		///< Account (Account Logout Error)

#	define NETWORK_CODE_ERR_PLY_INVALID		0x09		///< Player (Player Login Error)
#	define NETWORK_CODE_ERR_PLY_LOGGED		0x0A
#	define NETWORK_CODE_ERR_PLY_BAN			0x0B
#	define NETWORK_CODE_ERR_PLY_NOT_EXIT	0x0C		///< Player (Player Logout Error)

#define NETWORK_TYPE_LOG_IN					0x01	///< Login packet (1) - (todo: convert to centralized login)
#	define NETWORK_CODE_LOG_IN_REQUEST		0x00		///< Request (check client integrity)
#	define NETWORK_CODE_LOG_IN_ACCOUNT		0x01		///< Account Login
#	define NETWORK_CODE_LOG_IN_PLAYER		0x02		///< Player Login
#	define NETWORK_CODE_LOG_IN_PALYER_ACK	0x03		///< Player Login Ack (send all world data)

#define NETWORK_TYPE_LOG_OUT				0x02	///< Logout packet (2)
#	define NETWORK_CODE_LOG_OUT_PLAYER		0x00		///< Player Logout Request
#	define NETWORK_CODE_LOG_OUT_ACCOUNT		0x01		///< Account Logout Request

#define NETWORK_TYPE_WORLD					0x03	///< World packet (3)
#	define NETWORK_CODE_WORLD_CHECK			0x00		///< World Integrity Check
#	define NETWORK_CODE_WORLD_PRELOAD		0x02		///< World Preloading (Check Ack)
#	define NETWORK_CODE_WORLD_LOAD			0x03		///< World Loading (Related to Update)
#	define NETWORK_CODE_WORLD_DOWNLOAD		0x04		///< World Donwloading (Check Error Response)
#	define NETWORK_CODE_WORLD_UPDATE		0x05		///< World Entity Update

#define NETWORK_TYPE_MOVEMENT				0x04	///< Movement packet (4)
#	define NETWORK_CODE_MOVEMENT_WALK		0x00		///< Movement Walk
#	define NETWORK_CODE_MOVEMENT_RUN		0x01		///< Movement Run
#	define NETWORK_CODE_MOVEMENT_JUMP		0x02		///< Movement Jump
#	define NETWORK_CODE_MOVEMENT_FLY		0x03		///< Movement Fly
#	define NETWORK_CODE_MOVEMENT_RIDE		0x04		///< Movement Ride Pet

#define NETWORK_TYPE_TALK					0x05	///< Talk packet (5) - (todo: convert to udp)
#	define NETWORK_CODE_TALK_PUBLIC			0x00		///< Talk to public (area)
#	define NETWORK_CODE_TALK_PLAYER			0x01		///< Talk to player (private player)
#	define NETWORK_CODE_TALK_CLAN			0x02		///< Talk to clan (private clan)
#	define NETWORK_CODE_TALK_BROADCAST		0x03		///< Talk to all (console broadcast)
#	define NETWORK_CODE_TALK_GMS			0x04		///< Talk to GMs only (private GMs)

#define NETWORK_TYPE_CHARACTER				0x06
#	define NETWORK_CODE_CHARACTER_UPDATE

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct PacketError				// Incoming / Outgoing
{
	uint8 Code;

	// Attributes
	// int8 Payload[1];
};

struct PacketLoginRequest		// Incoming
{
    uint8 MD5[0x10];

	struct
	{
		uint8 Major, Minor, Revision;
	} Version;
};

struct PacketLoginAccount		// Incoming
{
    char Name[ACCOUNT_NAME_SIZE];
    char Password[ACCOUNT_PASS_SIZE];
};

struct PacketLoginAccountAck	// Outgoing
{
	uint32 Count;
	struct AccountPlayerInfo Players[ACCOUNT_PLAYER_MAX_SIZE];
};

struct PacketLoginPlayer		// Incoming
{
	uint8 Index; //< Index of the player to log in
};

struct PacketLoginPlayerAck		// Outgoing
{
	struct PlayerData Player;	//< todo: make an intermediate object with less info
};

struct PacketWorldCheck			// Incoming
{
	uint32	SceneIndex;
	uint8	CheckSum[0x10];
};

struct PacketWorldUpdate		// Outgoing
{
	

	struct {
		uint32				Index;
		struct Vector3f		Position;
		struct Quaternion	Rotation;
	} EntityList[;

	uint32 EntityCount;
};

union IncomingPacketData
{
	struct PacketError			Error;
	struct PacketLoginRequest	Request;
    struct PacketLoginAccount	LoginAccount;
	struct PacketLoginPlayer	LoginPlayer;
	struct PacketWorldCheck		WorldCheck;
    char 						Buffer[NETWORK_MAX_LENGTH];
};

union OutgoingPacketData
{
	struct PacketError				Error;
	struct PacketLoginAccountAck	LoginAccountAck;
	struct PacketLoginPlayerAck		LoginPlayerAck;
    char 							Buffer[NETWORK_MAX_LENGTH];
};

struct ConnectionData
{
    int32						Parser;			///< Parser state
    uint8						Type;			///< Packet type
	uint8						Code;			///< Packet type code
    uint8 						PacketLength;	///< Packet data length
	uint8						CurrentLength;	///< Current lenght data
	union IncomingPacketData	IncomingPacket; ///< Incoming packet data
	union OutgoingPacketData	OutgoingPacket; ///< Outgoing packet data
	struct SocketData			Socket;			///< Socket data
};

#include <Game/User.h>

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
