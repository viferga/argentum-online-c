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
#include <Config.h>
#include <Types.h>
#include <Network/Protocol.h>
#include <Game/User.h>
#include <Database/Default.h>
#include <Database/Account.h>
#include <Database/Player.h>

#include <string.h> // strcpy

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct SocketData	SocketListen;		///< Client socket struct
Mutex				ListenerMutex;		///< Socket listen mutex
Thread				ListenerThread;		///< Socket listen thread

////////////////////////////////////////////////////////////
// Packets
////////////////////////////////////////////////////////////
bool HandlePacketRequest(struct UserData * User);
bool HandlePacketLoginAccount(struct UserData * User);
bool HandlePacketLoginPlayer(struct UserData * User);

////////////////////////////////////////////////////////////
/// Protocol initializer
////////////////////////////////////////////////////////////
bool ProtocolInitialize(uint16 Port)
{
	// Initialize socket helper (Win32)
	SocketHelperInitialize();

	// Initialize Socket mutex
	MutexInitialize(&ListenerMutex);

	SocketListen.Type = InvalidSocket();

	if (!SocketListenPort(&SocketListen, Port))
		return false;

	// Launch the thread
	ThreadLaunch(&ListenerThread, (FuncType)&ProtocolListener, NULL);

	return true;
}

////////////////////////////////////////////////////////////
/// Protocol destroyer
////////////////////////////////////////////////////////////
bool ProtocolDestroy()
{
	// Close socket
	if (!SocketClose(&SocketListen))
		return false;

	// Destroy socket helper
	SocketHelperCleanup();

	// Destroy mutex
	MutexDestroy(&ListenerMutex);

	return true;
}

////////////////////////////////////////////////////////////
/// Socket listener proc
////////////////////////////////////////////////////////////
void ProtocolListener()
{
	do
	{
		struct SocketData Socket;

		if (SocketAccept(&SocketListen, &Socket) == Done)
		{
			struct UserData * User;

			// Create it
			User = UserCreate();

			memcpy(&User->Connection.Socket, &Socket, sizeof(struct SocketData));

			UsersAdd(User);

			// Launch thread
			ThreadLaunch(&User->ThreadData, (FuncType)&UserParseData, (void*)User);
		}
	} while (SocketIsValid(&SocketListen));
}

////////////////////////////////////////////////////////////
/// Protocol parser
////////////////////////////////////////////////////////////
bool ProtocolParser(struct UserData * User, uint8 * Data, int32 DataSize)
{
	int32 i; uint8 ByteData;

	for (i = 0; i < DataSize; i++)
	{
		ByteData = Data[i];

		switch (User->Connection.Parser)
		{
			case PARSER_WAITING_PREAMBLE :
				if (ByteData ==  NETWORK_PREAMBLE)
					User->Connection.Parser = PARSER_WAITING_TYPE;
				break;

			case PARSER_WAITING_TYPE :
				User->Connection.Type = ByteData;
				User->Connection.Parser = PARSER_WAITING_CODE;
				break;

			case PARSER_WAITING_CODE :
				User->Connection.Code = ByteData;
				User->Connection.Parser = PARSER_WAITING_LENGTH;
				break;

			case PARSER_WAITING_LENGTH :
				User->Connection.PacketLength = ByteData;
				User->Connection.Parser = PARSER_WAITING_CLENGTH;
				break;

			case PARSER_WAITING_CLENGTH :

				if (User->Connection.PacketLength + ByteData != 255)
				{
					User->Connection.Parser = PARSER_WAITING_PREAMBLE;
	                break;
				}

				if (ByteData == 0)
				{
					User->Connection.Parser = PARSER_WAITING_PREAMBLE;
					return ProtocolHandleUser(User);
				}

				if (ByteData > 0)
				{
					User->Connection.CurrentLength = 0;
					User->Connection.Parser = PARSER_WAITING_DATA;
				}
				break;

			case PARSER_WAITING_DATA :
				User->Connection.Packet.Buffer[User->Connection.CurrentLength++] = ByteData;

				if (User->Connection.CurrentLength == User->Connection.PacketLength)
				{
					User->Connection.Parser = PARSER_WAITING_PREAMBLE;

					// Return false if the data is wrong
					return ProtocolHandleUser(User);
				}
				break;
		}
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Handles incoming data socket
////////////////////////////////////////////////////////////
bool ProtocolHandleUser(struct UserData * User)
{
	switch (User->Connection.Type)
	{
		case NETWORK_TYPE_LOG :
		{
			switch (User->Connection.Code)
			{
				case NETWORK_CODE_LOG_IN_REQUEST :
				{
					return HandlePacketRequest(User);
				}

				case NETWORK_CODE_LOG_IN_ACCOUNT :
				{
					return HandlePacketLoginAccount(User);
				}

				case NETWORK_CODE_LOG_IN_PLAYER :
				{
					return HandlePacketLoginPlayer(User);
				}

				case NETWORK_CODE_LOG_OUT_ACCOUNT :
				{
					//return HandlePacketLogoutAccount(User);
				}

				case NETWORK_CODE_LOG_OUT_PLAYER :
				{
					//return HandlePacketLogoutPlayer(User);
				}

				// If packet code is another else...
				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}
		}

		case NETWORK_TYPE_WALK :
		{
			switch (User->Connection.Code)
			{
				//case TODO :
				//{
				//	return HandlePacketRun(User);
				//}


				// If packet code is another else...
				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}
		}

		case NETWORK_TYPE_TALK :
		{
			switch (User->Connection.Code)
			{


				// If packet code is another else...
				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}
		}

		// If packet type is another else...
		default :
		{
			ProtocolSendError(User, NETWORK_CODE_ERR_TYPE_INVALID);
			return false;
		}
	}

    return false;
}

////////////////////////////////////////////////////////////
/// Protocol send error
////////////////////////////////////////////////////////////
void ProtocolSendError(struct UserData * User, uint32 Code)
{
	ProtocolSendData(User, NETWORK_TYPE_ERROR, Code, NULL, 0);
}

////////////////////////////////////////////////////////////
/// Protocol send data procediment
////////////////////////////////////////////////////////////
void ProtocolSendData(struct UserData * User, uint8 Type, uint8 Code, void * Data, int8 Size)
{
	// Buffer data
	int8 Buffer[0xFF];

	if (!SocketIsValid(&User->Connection.Socket)) return;

	// Set buffer initial data
	Buffer[0] = NETWORK_PREAMBLE;
	Buffer[1] = Type;
	Buffer[2] = Code;
	Buffer[3] = Size;
	Buffer[4] = ~Size;

	// Put data into buffer
	if ( Size > 0 )
	{
		memcpy(&Buffer[5], Data, Size);
	}

	// Send data to Server
	SocketSend(&User->Connection.Socket, &Buffer[0], Size + 5);
}

////////////////////////////////////////////////////////////
/// Protocol packet request handler
////////////////////////////////////////////////////////////
bool HandlePacketRequest(struct UserData * User)
{
	if (User->Connection.PacketLength == sizeof(struct PacketLoginRequest))
	{
		#if (COMPILE_TYPE == DEBUG_MODE)
			// Use a predefined md5 code for debug
			char MD5Code[0x10] = "abcdefghijklmnop";
		#else
			// Get md5 code (todo)
			char MD5Code[0x10] = "0000000000000000";
		#endif

		// Check client integrity
		if ((strcmp(User->Connection.Packet.Request.MD5, MD5Code) != 0) ||
			(User->Connection.Packet.Request.Version.Major != APPLICATION_MAJOR_VERSION) ||
			(User->Connection.Packet.Request.Version.Minor != APPLICATION_MINOR_VERSION) ||
			(User->Connection.Packet.Request.Version.Revision != APPLICATION_MICRO_VERSION) )
		{
			// Send ack to the user
			ProtocolSendData(User, NETWORK_TYPE_LOG, NETWORK_CODE_LOG_IN_REQUEST, NULL, 0);
			return true;
		}
		else
		{
			// Send error to the user
			ProtocolSendError(User, NETWORK_CODE_ERR_REQ_INVALID);
			return false;
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Protocol packet login account handler
////////////////////////////////////////////////////////////
bool HandlePacketLoginAccount(struct UserData * User)
{
	if (User->Connection.PacketLength == sizeof(struct PacketLoginAccount))
	{
		// Login the account
		if (AccountLogin(&User->Account, User->Connection.Packet.Login.Account))
		{
			// If the account is logged
			if (User->Account.Logged)
			{
				// Send the error
				ProtocolSendError(User, NETWORK_CODE_ERR_ACC_LOGGED);
				return false;
			}
			else
			{
				if (User->Account.Banned)
				{
					// The account is banned
					ProtocolSendError(User, NETWORK_CODE_ERR_ACC_BAN);
					return false;
				}
				else
				{
					// Check the password
					if (!AccountCheckPassword(&User->Account, User->Connection.Packet.Login.Password))
					{
						// The password is wrong
						ProtocolSendError(User, NETWORK_CODE_ERR_ACC_PASSW);
						return false;
					}
					else
					{
						uint32 i;
						struct PacketLoginAccountAck LoginAccountAck = { 0 };

						// Set packet data
						LoginAccountAck.Count = User->Account.Count;

						for (i = 0; i < LoginAccountAck.Count; i++)
						{
							// Copy the name
							strcpy(LoginAccountAck.Players[i].Name, User->Account.Players[i].Name);

							// Copy the stats
							LoginAccountAck.Players[i].Dead		= (User->Account.Players[i].Stats.MinHP == 0);
							LoginAccountAck.Players[i].Gold		= User->Account.Players[i].Stats.Gold;
							LoginAccountAck.Players[i].Level	= User->Account.Players[i].Stats.Level;

							// Copy aparence (todo)
							// LoginAccountAck.Players[i].Aparence = User->Account.Players[i].
						}

						// Send packet
						ProtocolSendData(User, NETWORK_TYPE_LOG, NETWORK_CODE_LOG_IN_ACCOUNT, &LoginAccountAck,
										 sizeof(uint32) + sizeof(struct PacketLoginAccPlyInfo) * LoginAccountAck.Count);
						return true;
					}
				}
			}
		}
		else
		{
			// The account name doesn't exist
			ProtocolSendError(User, NETWORK_CODE_ERR_ACC_INVALID);
			return false;
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Protocol packet player handler
////////////////////////////////////////////////////////////
bool HandlePacketLoginPlayer(struct UserData * User)
{
	if (User->Connection.PacketLength == sizeof(struct PacketLoginPlayer))
	{
		// If the user is logged
		//if (User->Logged)
		//{
		//	// Send the error
		//	ProtocolSendError(User, NETWORK_ERROR_USR_LOG);
		//	return false;
		//}

		// todo ..

		// Login the player
		//return PlayerLogin(User);
	}

	return false;
}
