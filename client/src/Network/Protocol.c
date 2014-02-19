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
#include <Network/Protocol.h>	//< Network includes

#include <System/MD5.h>			//< System includes

#include <Game/User.h>			//< Game includes
#include <Game/Login.h>
#include <Game/Application.h>

////////////////////////////////////////////////////////////
/// Packets handlers
////////////////////////////////////////////////////////////
bool PacketHandleResult();
bool PacketHandleAccount();

////////////////////////////////////////////////////////////
/// Create connection
////////////////////////////////////////////////////////////
void ProtocolInitialize()
{
	// Initialize socket helper from Win32
	SocketHelperInitialize();

	// Set network status
	NetworkConnection.Status = NETWORK_STATUS_INITIALIZED;
}

////////////////////////////////////////////////////////////
/// Destroy connection
////////////////////////////////////////////////////////////
void ProtocolDestroy()
{
	if (NetworkConnection.Status != NETWORK_STATUS_DESTROYED)
	{
		// Clean the socket helper from Win32
		SocketHelperCleanup();
	}
}

////////////////////////////////////////////////////////////
/// Get the client connection status
////////////////////////////////////////////////////////////
uint32 ProtocolGetStatus()
{
	return NetworkConnection.Status;
}

////////////////////////////////////////////////////////////
/// Connect to the server
////////////////////////////////////////////////////////////
void ProtocolConnect()
{
	if (NetworkConnection.Status != NETWORK_STATUS_CONNECTED)
	{
		// Try to connect
		if (SocketConnect(&NetworkConnection.Socket, NETWORK_CONNECTION_PORT, NETWORK_CONNECTION_IP, 5.0f))
		{
			// Initialize user
			UserReset();

			// Any more thing to reset?
			// ...

			// Connected
			NetworkConnection.Status = NETWORK_STATUS_CONNECTED;

			// Launch the thread
			ThreadLaunch(&NetworkConnection.SocketThread, (FuncType)&ProtocolListen, NULL);

			// Send packet request to server
			PacketSendRequest();
		}
		else
		{
			// Disconnect from the server
			SocketClose(&NetworkConnection.Socket);

			// Show the message error
			MessageError("ProtocolConnect", "An error ocurred when the client was trying to connect to the server.");
		}
	}
}

////////////////////////////////////////////////////////////
/// Disconnect from the server
////////////////////////////////////////////////////////////
bool ProtocolDisconnect()
{
	if (NetworkConnection.Status == NETWORK_STATUS_CONNECTED)
	{
		if (SocketClose(&NetworkConnection.Socket) == Done)
		{
			 // Wait until the thread finishes
			ThreadWait(&NetworkConnection.SocketThread);

			// Terminate thread
			ThreadTerminate(&NetworkConnection.SocketThread);

			// Update connection status
			NetworkConnection.Status = NETWORK_STATUS_DISCONNECTED;

			return true;
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Listen procediment
////////////////////////////////////////////////////////////
void ProtocolListen()
{
	while (NetworkConnection.Status == NETWORK_STATUS_CONNECTED)
	{
		// Socket incoming buffer
		uint8 Buffer[NETWORK_CONNECTION_SOCKET_MAX_SIZE];

		// Socket incoming data size
		uint32 SizeRecived = 0;

		// Check the result of the socket
		enum SocketStatus Result;

		// Recive data
		Result = SocketReceive(&NetworkConnection.Socket, Buffer, NETWORK_CONNECTION_SOCKET_MAX_SIZE, &SizeRecived);

		// Handle the result
		switch (Result)
		{
			case Done :
			{
				// Parse the data
				if (!ProtocolParser(Buffer, SizeRecived))
				{
					// Handle error

					return;
				}

				break;
			}

			case Disconnected :
			{
				// Disconnect
				ProtocolDisconnect();
				break;
			}

			default :
			{
				// Disconnect
				ProtocolDisconnect();

				// Set error status
				NetworkConnection.Status = NETWORK_STATUS_ERROR;
				break;
			}
		}
	}
}

////////////////////////////////////////////////////////////
/// Get properly the size of an outgoing packet
////////////////////////////////////////////////////////////
uint32 ProtocolPacketGetSize()
{
	// todo

	switch (NetworkConnection.Outgoing.Header.Type)
	{
		case NETWORK_TYPE_ERROR :
		{
			return NETWORK_PACKET_DATA_EMPTY;
		}

		case NETWORK_TYPE_LOG_IN :
		{
			switch (NetworkConnection.Outgoing.Header.Code)
			{
				case NETWORK_CODE_LOG_IN_REQUEST :
				{
					return sizeof(struct PacketLoginRequest);
				}

				case NETWORK_CODE_LOG_IN_ACCOUNT :
				{
					return sizeof(struct PacketLoginAccount);
				}

				case NETWORK_CODE_LOG_IN_PLAYER :
				{
					return sizeof(struct PacketLoginPlayer);
				}
			}

			break;
		}

		case NETWORK_TYPE_LOG_OUT :
		{
			switch (NetworkConnection.Outgoing.Header.Code)
			{
				case NETWORK_CODE_LOG_OUT_ACCOUNT :
				{
					return NETWORK_PACKET_DATA_EMPTY;
				}

				case NETWORK_CODE_LOG_OUT_PLAYER :
				{
					return NETWORK_PACKET_DATA_EMPTY;
				}
			}

			break;
		}

		case NETWORK_TYPE_WORLD :
		{
			switch (NetworkConnection.Outgoing.Header.Code)
			{
				case NETWORK_CODE_WORLD_CHECK :
				{
					return sizeof(struct PacketWorldCheck);
				}
			}

			break;
		}
	}
	

	// If invalid type or code
	return NETWORK_PACKET_INVALID_SIZE;
}

////////////////////////////////////////////////////////////
/// Check properly the size of an incoming packet
////////////////////////////////////////////////////////////
bool ProtocolPacketCheckSize()
{
	uint32 Size = NetworkConnection.Incoming.Header.DataSize;

	switch (NetworkConnection.Incoming.Header.Type)
	{
		case NETWORK_TYPE_ERROR :
		{
			return (Size == NETWORK_PACKET_DATA_EMPTY);
		}

		case NETWORK_TYPE_LOG_IN :
		{
			switch (NetworkConnection.Incoming.Header.Code)
			{
				case NETWORK_CODE_LOG_IN_REQUEST :
				{
					return (Size == NETWORK_PACKET_DATA_EMPTY);
				}

				case NETWORK_CODE_LOG_IN_ACCOUNT :
				{
					return (Size % sizeof(struct AccountPlayerInfo) == 0);
				}

				case NETWORK_CODE_LOG_IN_PLAYER :
				{
					return (Size == sizeof(struct PacketLoginPlayerAck));
				}
			}

			break;
		}

		case NETWORK_TYPE_LOG_OUT :
		{
			switch (NetworkConnection.Incoming.Header.Code)
			{
				case NETWORK_CODE_LOG_OUT_ACCOUNT :
				{
					return (Size == NETWORK_PACKET_DATA_EMPTY);
				}

				case NETWORK_CODE_LOG_OUT_PLAYER :
				{
					return (Size == NETWORK_PACKET_DATA_EMPTY);
				}
			}

			break;
		}

		case NETWORK_TYPE_ENVIRONMENT :
		{
			switch (NetworkConnection.Incoming.Header.Code)
			{
				case NETWORK_CODE_ENVIRONMENT_AUDIO :
				{
					return (Size == sizeof(struct PacketEnvironmentAudio));
				}

				case NETWORK_CODE_ENVIRONMENT_SOUND :
				{
					return (Size == sizeof(struct PacketEnvironmentSound));
				}

				case NETWORK_CODE_ENVIRONMENT_FOG :
				{
					return (Size == sizeof(struct PacketEnvironmentFog) ||
							Size == NETWORK_PACKET_DATA_EMPTY);
				}
			}

			break;
		}
	}



	// Invalid size
	return false;
}

////////////////////////////////////////////////////////////
/// Protocol parser
////////////////////////////////////////////////////////////
bool ProtocolParser(uint8 * Buffer, uint32 BufferSize)
{
	uint32 i;

	for (i = 0; i < BufferSize; i++)
	{
		switch (NetworkConnection.ParserStatus)
		{
			case NETWORK_PARSER_WAITING_PREAMBLE :
			{
				if (Buffer[i] == NETWORK_PARSER_PREAMBLE)
				{
					// Get preamble token
					NetworkConnection.Incoming.Header.Preamble = Buffer[i];

					// Start parsing packet
					NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_TYPE;
				}
				break;
			}

			case NETWORK_PARSER_WAITING_TYPE :
			{
				// Get packet type
				NetworkConnection.Incoming.Header.Type = Buffer[i];

				// Wait for packet code
				NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_CODE;
				break;
			}

			case NETWORK_PARSER_WAITING_CODE :
			{
				// Get packet code
				NetworkConnection.Incoming.Header.Code = Buffer[i];

				// Wait for packet lenght
				NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_LENGTH;
				break;
			}

			case NETWORK_PARSER_WAITING_LENGTH :
			{
				// Obtain packet data length
				NetworkConnection.Incoming.Header.DataSize = Buffer[i];

				// Wait for checksum
				NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_CLENGTH;
				break;
			}

			case NETWORK_PARSER_WAITING_CLENGTH :
			{
				// Check integrity
				if (NetworkConnection.Incoming.Header.DataSize + Buffer[i] != NETWORK_PACKET_LENGTH)
				{
					// Error, wait for next packet
					NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_PREAMBLE;

	                break;
				}

				// If no data attached, handle user directly
				if (NetworkConnection.Incoming.Header.DataSize == 0)
				{
					// Wait for next packet
					NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_PREAMBLE;

					// Handle packet without data
					return (ProtocolPacketCheckSize() ? ProtocolHandleData() : false);
				}

				// If attached data, parse it
				if (NetworkConnection.Incoming.Header.DataSize > 0)
				{
					// Set current data counter to first byte of the structure
					NetworkConnection.CurrentLength = NETWORK_PACKET_HEADER_LENGTH;

					// Start parsing data
					NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_DATA;

					break;
				}

				break;
			}

			case NETWORK_PARSER_WAITING_DATA :
			{
				// Get the data
				NetworkConnection.Incoming.Buffer[NetworkConnection.CurrentLength++] = Buffer[i];

				// If data is read completely
				if ((NetworkConnection.CurrentLength - NETWORK_PACKET_HEADER_LENGTH) ==
					 NetworkConnection.Incoming.Header.DataSize)
				{
					// Wait for the next packet
					NetworkConnection.ParserStatus = NETWORK_PARSER_WAITING_PREAMBLE;

					// Return false if the data is wrong
					return (ProtocolPacketCheckSize() ? ProtocolHandleData() : false);
				}

				break;
			}
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Handles incoming data socket
////////////////////////////////////////////////////////////
bool ProtocolHandleData()
{
	/*
	if (UserGetData()->Logged == false)
	{
		switch (NetworkConnection.Type)
		{
			case NETWORK_TYPE_LOGIN :
				switch (NetworkConnection.Code)
				{
					case NETWORK_CODE_RESULT :
						return PacketHandleResult();

					case NETWORK_CODE_ACCOUNT :
						return PacketHandleAccount();
				}

			default : // If packet type is another else...
				return false;
		}
	}
	else
	{
		switch (NetworkConnection.Type)
		{
			// More packets ...
		}
	}
	*/

    return false;
}

////////////////////////////////////////////////////////////
/// Handle the result packet
////////////////////////////////////////////////////////////
bool PacketHandleResult()
{
	/*
	// Check the integrity
	if (NetworkConnection.PacketLength != sizeof(struct PacketBool))
		return false;

	// Check if the request code was sucessful
	if (NetworkConnection.Packet.Boolean.Value == true)
	{
		struct PacketLogin LoginStruct;

		strcpy(LoginStruct.User, UserGetData()->Name);
		strcpy(LoginStruct.Password, UserGetData()->Password);

		ProtocolSendData(NETWORK_TYPE_LOGIN, NETWORK_CODE_LOGIN, &LoginStruct, sizeof(struct PacketLogin));
		return true;
	}
	else
	{
		MessageError("Error", "Server connection Error!\n");
		return false;
	}
	*/

	return false;
}

////////////////////////////////////////////////////////////
/// Handle the account packet
////////////////////////////////////////////////////////////
bool PacketHandleAccount()
{
	/*
	uint32 i;

	// Update account state
	GameSetStatus(GAME_ACCOUNT);

	// Get the data
	for (i = 0; i < 6; i++)
	{
		sreadfield(UserGetData()->Players[i].Name, NetworkConnection.Packet.Account.Buffer, ';', i);
		
		if (!strlen(UserGetData()->Players[i].Name))
			break;
	
		UserGetData()->PlayersSize++;
	}

	// Show accounts
	AccountOpen();

	return true;
	*/

	return false;
}

////////////////////////////////////////////////////////////
/// Protocol send data procediment
////////////////////////////////////////////////////////////
void ProtocolSendData(uint8 Type, uint8 Code)
{
	uint32 Size;

	if (!SocketIsValid(&NetworkConnection.Socket)) return;

	// Set buffer initial data
	NetworkConnection.Outgoing.Header.Preamble	= NETWORK_PARSER_PREAMBLE;
	NetworkConnection.Outgoing.Header.Type		= Type;
	NetworkConnection.Outgoing.Header.Code		= Code;
	
	Size = ProtocolPacketGetSize();

	if (Size != NETWORK_PACKET_INVALID_SIZE && Size <= NETWORK_PACKET_DATA_LENGTH)
	{
		// Update size
		NetworkConnection.Outgoing.Header.DataSize = Size;
		NetworkConnection.Outgoing.Header.Checksum = ~Size;

		// Send data to user
		SocketSend(&NetworkConnection.Socket,
				   &NetworkConnection.Outgoing.Buffer[0],
				   NetworkConnection.Outgoing.Header.DataSize + NETWORK_PACKET_HEADER_LENGTH);
	}
}

////////////////////////////////////////////////////////////
///  Protocol packet request sender
////////////////////////////////////////////////////////////
void PacketSendRequest()
{
	// Get MD5 File
	#if COMPILE_TYPE == RELEASE_MODE
        #if PLATFORM_TYPE == PLATFORM_WINDOWS
            MD5File("Client.exe", NetworkConnection.Outgoing.Packet.Request.MD5);
        #else
            MD5File("Client", NetworkConnection.Outgoing.Packet.Request.MD5);
        #endif
	#else
		strcpy((char*)NetworkConnection.Outgoing.Packet.Request.MD5, "abcdefghijklmnop");
	#endif

	// Update application version
	NetworkConnection.Outgoing.Packet.Request.Version.Major		= APPLICATION_MAJOR_VERSION;
	NetworkConnection.Outgoing.Packet.Request.Version.Minor		= APPLICATION_MINOR_VERSION;
	NetworkConnection.Outgoing.Packet.Request.Version.Revision	= APPLICATION_MICRO_VERSION;

	// Send packet
	ProtocolSendData(NETWORK_TYPE_LOG_IN, NETWORK_CODE_LOG_IN_REQUEST);
}
