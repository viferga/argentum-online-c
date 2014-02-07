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
#include <Network/ProtocolDef.h>		///< Network includes

////////////////////////////////////////////////////////////
// Protocol connection definitions
////////////////////////////////////////////////////////////
#define NETWORK_CONNECTION_IP				"127.0.0.1"	///< Default Server IP

////////////////////////////////////////////////////////////
// Protocol connection status definitions
////////////////////////////////////////////////////////////
#define NETWORK_STATUS_INITIALIZED			0x00
#define NETWORK_STATUS_CONNECTED			0x01
#define NETWORK_STATUS_DISCONNECTED			0x02
#define NETWORK_STATUS_ERROR				0x03
#define NETWORK_STATUS_DESTROYED			0x04

////////////////////////////////////////////////////////////
// Packet definition
////////////////////////////////////////////////////////////
#define IncomingPacketData ServerToClientPacketData
#define OutgoingPacketData ClientToServerPacketData

////////////////////////////////////////////////////////////
// Connection data
////////////////////////////////////////////////////////////

struct ConnectionData
{
    uint32						ParserStatus;		///< Parser state
	uint32						CurrentLength;		///< Current lenght data
	union IncomingPacketData	Incoming;			///< Incoming packet data
	union OutgoingPacketData	Outgoing;			///< Outgoing packet data
	struct SocketData			Socket;				///< Socket data
	uint32						Status;				///< Connection status controller
	Thread						SocketThread;		///< Protocol thread proc
	Mutex						SocketMutexData;	///< Mutex for the socket proc

}								NetworkConnection;	///< Connection declare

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
/// Get the client connection status
////////////////////////////////////////////////////////////
uint32 ProtocolGetStatus();

////////////////////////////////////////////////////////////
/// Listen procediment
///
/// \return Nothing
////////////////////////////////////////////////////////////
void ProtocolListen();

////////////////////////////////////////////////////////////
/// Parser procediment
///
/// \param Buffer : stream of bytes (data buffer)
/// \param BufferSize : size of the data buffer
///
/// \return Nothing
////////////////////////////////////////////////////////////
bool ProtocolParser(uint8 * Buffer, uint32 BufferSize);

////////////////////////////////////////////////////////////
/// Incoming data manager procediment
///
/// \return true : If the managment was sucessful
////////////////////////////////////////////////////////////
bool ProtocolHandleData();

////////////////////////////////////////////////////////////
/// Protocol send data procediment
///
/// \param Type : Protocol type ID
/// \param Code : Protocol type code ID
///
/// \return Nothing
////////////////////////////////////////////////////////////
void ProtocolSendData(uint8 Type, uint8 Code);

////////////////////////////////////////////////////////////
// Packet senders
////////////////////////////////////////////////////////////
void PacketSendRequest();

#endif // NETWORK_PROTOCOL_H
