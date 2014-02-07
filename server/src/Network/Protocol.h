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
// Packet definition
////////////////////////////////////////////////////////////
#define IncomingPacketData ClientToServerPacketData
#define OutgoingPacketData ServerToClientPacketData

////////////////////////////////////////////////////////////
// Connection data
////////////////////////////////////////////////////////////
struct ConnectionData
{
    uint32						ParserStatus;	///< Parser state
	uint32						CurrentLength;	///< Current lenght data
	union IncomingPacketData	Incoming;		///< Incoming packet data
	union OutgoingPacketData	Outgoing;		///< Outgoing packet data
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
bool ProtocolParser(struct UserData * User, uint8 * Buffer, uint32 BufferSize);

////////////////////////////////////////////////////////////
/// Incoming user data manager procediment
////////////////////////////////////////////////////////////
bool ProtocolHandleIncomingData(struct UserData * User);

////////////////////////////////////////////////////////////
/// Protocol send error
////////////////////////////////////////////////////////////
void ProtocolSendError(struct UserData * User, uint32 Code);

////////////////////////////////////////////////////////////
/// Protocol send data procediment
///
/// \param User : User pointer
/// \param Type : Protocol type ID
/// \param Code : Protocol type code ID
///
/// \return Nothing
////////////////////////////////////////////////////////////
void ProtocolSendData(struct UserData * User, uint8 Type, uint8 Code);

////////////////////////////////////////////////////////////
// Packet Senders
////////////////////////////////////////////////////////////
void PacketSendLoginAccountAck(struct UserData * User);

void PacketSendLoginPlayerAck(struct UserData * User);


void PacketSendEnvironmentAudio(struct UserData * User);

void PacketSendEnvironmentSound(struct UserData * User);

void PacketSendEnvironmentFog(struct UserData * User);


#endif // NETWORK_PROTOCOL_H
