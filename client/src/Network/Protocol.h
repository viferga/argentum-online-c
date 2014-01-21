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
#include <Network/Socket.h>

////////////////////////////////////////////////////////////
// Protocol parser definitions
////////////////////////////////////////////////////////////
#define PARSER_WAITING_PREAMBLE		0
#define PARSER_WAITING_TYPE			1
#define PARSER_WAITING_CODE			2
#define PARSER_WAITING_LENGTH		3
#define PARSER_WAITING_CLENGTH		4
#define PARSER_WAITING_DATA			5

////////////////////////////////////////////////////////////
// Protocol data definitions
////////////////////////////////////////////////////////////
#define NETWORK_BUFFER_LENGTH		0xFD		///< (Data Size - Packet Header)
#define NETWORK_PREAMBLE			0x73		///< Parser Preamble
#define NETWORK_CONNECTION_PORT		12993		///< Server Port
#define NETWORK_CONNECTION_IP		"127.0.0.1"	///< Server IP

////////////////////////////////////////////////////////////
// Protocol connection status definitions
////////////////////////////////////////////////////////////
#define NETWORK_CONNECTED			0x00
#define NETWORK_DISCONNECTED		0x01
#define NETWORK_ERROR				0x02
#define NETWORK_DESTROYED			0x03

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
#	define NETWORK_CODE_ERR_PLY_BAN			0x0A
#	define NETWORK_CODE_ERR_PLY_NOT_EXIT	0x0B		///< Player (Player Logout Error)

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

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct PacketError				// Incoming / Outgoing
{
	uint8 Code;

	// Attributes
	// int8 Payload[1];
};

struct PacketLoginRequest		// Outgoing
{
    uint8 MD5[0x10];

	struct
	{
		uint8 Major, Minor, Revision;
	} Version;
};

struct PacketLoginAccount		// Outgoing
{
    char Account[ACCOUNT_NAME_SIZE];
    char Password[ACCOUNT_PASS_SIZE];
};

struct PacketLoginAccountAck	// Incoming
{
	uint32 Count;
	struct AccountPlayerInfo * Players;
};

struct PacketLoginPlayer		// Outgoing
{
	uint8 Index; //< Index of the player to log in
};

union IncomingPacketData
{
	struct PacketError				Error;
	struct PacketLoginAccountAck	AccountAck;
    char 							Buffer[NETWORK_BUFFER_LENGTH];
};

union OutgoingPacketData
{
	struct PacketError				Error;
	struct PacketLoginRequest		Request;
	struct PacketLoginAccount		Account;
	struct PacketLoginPlayer		Player;
    char 							Buffer[NETWORK_BUFFER_LENGTH];
};

struct Connection
{
    int32						Parser;			///< Parser state
    uint8						Type;			///< Packet type
	uint8						Code;			///< Packet type code
    uint8 						PacketLength;	///< Packet data length
	uint8						CurrentLength;	///< Current length data
	union IncomingPacketData	IncomingPacket;	///< Incoming packet data
	union OutgoingPacketData	OutgoingPacket;	///< Outgoing packet data

};

struct Connection NetworkConnection; ///< Connection declare

////////////////////////////////////////////////////////////
/// Switch on/off the socket listener
///
/// \return Nothing
////////////////////////////////////////////////////////////
// void ConnectionSwitch(bool value);

////////////////////////////////////////////////////////////
/// Initialize the connection with server
///
/// \return true if the connection has been successful
////////////////////////////////////////////////////////////
void ProtocolInitialize();

////////////////////////////////////////////////////////////
/// Destroy the connection with server
///
/// \return true if the connection has been destroyed
////////////////////////////////////////////////////////////
void ProtocolDestroy();

////////////////////////////////////////////////////////////
/// Connect to the server
////////////////////////////////////////////////////////////
void ProtocolConnect();

////////////////////////////////////////////////////////////
/// Disconnect from the server
////////////////////////////////////////////////////////////
bool ProtocolDisconnect();

////////////////////////////////////////////////////////////
/// Get the client socket
////////////////////////////////////////////////////////////
void ProtocolGetSocket(struct SocketData * Copy);

////////////////////////////////////////////////////////////
/// Get the client connection status
////////////////////////////////////////////////////////////
uint32 ProtocolGetStatus();

////////////////////////////////////////////////////////////
/// Set the client connection status
////////////////////////////////////////////////////////////
void ProtocolSetStatus(uint32 Status);

////////////////////////////////////////////////////////////
/// Protocol send data procediment
///
/// \param Type : Protocol type ID
/// \param Code : Protocol type code ID
/// \param Data : Data to send
/// \param Size : Size of data
///
/// \return Nothing
////////////////////////////////////////////////////////////
void ProtocolSendData(uint8 Type, uint8 Code, void * Data, int8 Size);

////////////////////////////////////////////////////////////
/// Listen procediment
///
/// \return Nothing
////////////////////////////////////////////////////////////
void ProtocolListen();

////////////////////////////////////////////////////////////
/// Parser procediment
///
/// \param Data : buffer recive data
/// \param DataSize : buffer size data
///
/// \return Nothing
////////////////////////////////////////////////////////////
void ProtocolParser(int8 * Data, int32 DataSize);

////////////////////////////////////////////////////////////
/// Incoming data manager procediment
///
/// \return true : If the managment was sucessful
////////////////////////////////////////////////////////////
bool ProtocolHandleData();

#endif // NETWORK_PROTOCOL_H
