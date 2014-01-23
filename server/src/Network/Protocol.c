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
#include <Network/Protocol.h>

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
		// Error packet

		case NETWORK_TYPE_ERROR :
		{
			// Handle error

			switch (User->Connection.Code)
			{
				case NETWORK_CODE_ERR_TYPE_INVALID :
				{
					
					break;
				}

				case NETWORK_CODE_ERR_CODE_INVALID :
				{
					
					break;
				}

				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}

			break;
		}

		// Login packet

		case NETWORK_TYPE_LOG_IN :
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

				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}

			break;
		}

		// Logout packet

		case NETWORK_TYPE_LOG_OUT :
		{
			switch (User->Connection.Code)
			{
				case NETWORK_CODE_LOG_OUT_PLAYER :
				{
					return HandlePacketLogoutAccount(User);
				}

				case NETWORK_CODE_LOG_OUT_PLAYER :
				{
					return HandlePacketLogoutPlayer(User);
				}

				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}

			break;
		}

		// World packet

		case NETWORK_TYPE_WORLD :
		{
			switch (User->Connection.Code)
			{
				case NETWORK_CODE_WORLD_CHECK :
				{
					return HandlePacketWorldCheck(User);
				}

				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}

			break;
		}

		// Movement packet

		case NETWORK_TYPE_MOVEMENT :
		{
			switch (User->Connection.Code)
			{
				case NETWORK_CODE_MOVEMENT_WALK :
				{
					return HandlePacketMovementWalk(User);
				}

				case NETWORK_CODE_MOVEMENT_RUN :
				{
					return HandlePacketMovementRun(User);
				}

				case NETWORK_CODE_MOVEMENT_JUMP :
				{
					return HandlePacketMovementJump(User);
				}

				case NETWORK_CODE_MOVEMENT_FLY :
				{
					return HandlePacketMovementFly(User);
				}

				case NETWORK_CODE_MOVEMENT_RIDE :
				{
					return HandlePacketMovementRide(User);
				}

				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}

			break;
		}

		case NETWORK_TYPE_TALK :
		{
			switch (User->Connection.Code)
			{
				case NETWORK_CODE_TALK_PUBLIC :
				{
					return HandlePacketTalkPublic(User);
				}

				case NETWORK_CODE_TALK_PLAYER :
				{
					return HandlePacketTalkPlayer(User);
				}

				case NETWORK_CODE_TALK_CLAN :
				{
					return HandlePacketTalkClan(User);
				}

				case NETWORK_CODE_TALK_BROADCAST :
				{
					return HandlePacketTalkBroadcast(User);
				}

				case NETWORK_CODE_TALK_GMS :
				{
					return HandlePacketTalkGMs(User);
				}

				default :
				{
					ProtocolSendError(User, NETWORK_CODE_ERR_CODE_INVALID);
					return false;
				}
			}
		}

		// If packet type is another else
		default :
		{
			ProtocolSendError(User, NETWORK_CODE_ERR_TYPE_INVALID);
			return false;
		}
	}

    return false;
}

// todo: HandleOutgoingData
//			a function executed by a timer of timer manager
//			with a specified delay (i.e. 30ms)
//			making a loop over all users and sending its packets
//			after sending, clear packets and restore buffer to 0
//
//			posible problem: more than one packet at a time
//			solution: make a buffer of packets, instead using just one
//					  (do this dinamically, otherwise it will be too overhead)
//
//			posible issue: will the parser handle properly multiple packets in just
//						   one incoming buffer?
//
//						   check it out.
//
//
//			for implementing it:
//				- create a counter of packets (out/in) and the buffers in
//				the Connection structure of the user
//				- remove protocol send data arguments (Data, Size), it will be
//				handled in the proc by a switch
//				- make the proc with a switch calculating the size and appending
//				the data to a buffer (not sending it) accumulating the whole size
//
//				- when we want to send a packet, it will not be sent at that moment,
//				it will be appended to the buffer and periodically the whole buffer
//				will be sent in a batch
//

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
	if ( Data != NULL && Size > 0 )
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
		if (APPLICATION_VERSION_CHECK(User->Connection.IncomingPacket.Request.Version.Major,
									  User->Connection.IncomingPacket.Request.Version.Minor,
									  User->Connection.IncomingPacket.Request.Version.Revision) &&
		    strcmp(User->Connection.IncomingPacket.Request.MD5, MD5Code) == 0)
		{
			// Send ack to the user
			ProtocolSendData(User, NETWORK_TYPE_LOG, NETWORK_CODE_LOG_IN_REQUEST, NULL, 0);
			return true;
		}
		else
		{
			// Send error to the user
			ProtocolSendError(User, NETWORK_CODE_ERR_REQ_INVALID);

			// Critical error (disconnect)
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
		uint32 Result = AccountLogin(&User->Account,
									 User->Connection.IncomingPacket.LoginAccount.Name,
									 User->Connection.IncomingPacket.LoginAccount.Password);

		// Handle the result
		switch (Result)
		{
			case ACCOUNT_LOGIN_ERROR_NONE :
			{
				uint32 PacketSize = 0;

				// Get players info of account
				AccountGetPlayersInfo(&User->Account,
									  User->Connection.OutgoingPacket.LoginAccountAck.Players,
									  &User->Connection.OutgoingPacket.LoginAccountAck.Count);

				// Get the size of packet
				PacketSize = sizeof(uint32) +
							 sizeof(struct AccountPlayerInfo) * User->Connection.OutgoingPacket.LoginAccountAck.Count;

				// Send players basic info
				ProtocolSendData(User, NETWORK_TYPE_LOG_IN, NETWORK_CODE_LOG_IN_ACCOUNT,
								&LoginAccountAck,
								PacketSize);
				break;
			}

			case ACCOUNT_LOGIN_ERROR_LOGGED :
			{
				ProtocolSendError(User, NETWORK_CODE_ERR_ACC_LOGGED);
				break;
			}

			case ACCOUNT_LOGIN_ERROR_BAN :
			{
				ProtocolSendError(User, NETWORK_CODE_ERR_ACC_BAN);
				break;
			}

			case ACCOUNT_LOGIN_ERROR_PASSWORD :
			{
				ProtocolSendError(User, NETWORK_CODE_ERR_ACC_PASSW);
				break;
			}

			case ACCOUNT_LOGIN_ERROR_NAME :
			{
				ProtocolSendError(User, NETWORK_CODE_ERR_ACC_INVALID);
				break;
			}
		}

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Protocol packet player login handler
////////////////////////////////////////////////////////////
bool HandlePacketLoginPlayer(struct UserData * User)
{
	if (User->Connection.PacketLength == sizeof(struct PacketLoginPlayer))
	{
		// Login the player
		uint32 Result = AccountPlayerLogin(&User->Account, User->Connection.IncomingPacket.LoginPlayer.Index);

		// Handle the result
		switch (Result)
		{
			case PLAYER_LOGIN_ERROR_NONE :
			{
				// Obtain player data from account
				AccountGetPlayerData(&User->Account, &User->Connection.OutgoingPacket.LoginPlayerAck.Player);

				// Send player data
				ProtocolSendData(User, NETWORK_TYPE_LOG_IN, NETWORK_CODE_LOG_IN_PLAYER,
								 &User->Connection.OutgoingPacket.LoginPlayerAck,
								 sizeof(struct LoginPlayerAck));

				break;
			}

			case PLAYER_LOGIN_ERROR_INVALID :
			{
				ProtocolSendError(User, NETWORK_CODE_ERR_PLY_INVALID);

				// Critical error (disconnect)
				return false;
			}

			case PLAYER_LOGIN_ERROR_LOGGED :
			{
				ProtocolSendError(User, NETWORK_CODE_ERR_PLY_LOGGED);
				break;
			}

			case PLAYER_LOGIN_ERROR_BAN :
			{
				ProtocolSendError(User, NETWORK_CODE_ERR_PLY_BAN);
				break;
			}
		}

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Protocol packet player logout handler
////////////////////////////////////////////////////////////
bool HandlePacketLogoutPlayer(struct UserData * User)
{
	if (User->Connection.PacketLength == 0)
	{
		uint32 Result = AccountPlayerLogout(&User->Account);

		// Handle the result
		switch (Result)
		{
			case PLAYER_LOGOUT_ERROR_NONE :
			{
				// Send ack to user
				ProtocolSendData(User, NETWORK_TYPE_LOG_OUT, NETWORK_CODE_LOG_OUT_PLAYER, NULL, 0);
				break;
			}

			case PLAYER_LOGOUT_ERROR_NOT_EXIT :
			{
				// Player cannot exit
				ProtocolSendError(User, NETWORK_CODE_ERR_PLY_NOT_EXIT);
				break;
			}
		}

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Protocol packet account logout handler
////////////////////////////////////////////////////////////
bool HandlePacketLogoutAccount(struct UserData * User)
{
	if (User->Connection.PacketLength == 0)
	{
		uint32 Result = AccountLogout(&User->Account);

		// Handle the result
		switch (Result)
		{
			case ACCOUNT_LOGOUT_ERROR_NONE :
			{
				// Send ack to user
				ProtocolSendData(User, NETWORK_TYPE_LOG_OUT, NETWORK_CODE_LOG_OUT_ACCOUNT, NULL, 0);
				break;
			}

			case ACCOUNT_LOGOUT_ERROR_NOT_EXIT :
			{
				// Player cannot exit
				ProtocolSendError(User, NETWORK_CODE_ERR_ACC_NOT_EXIT);
				break;
			}
		}

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Protocol packet world check
////////////////////////////////////////////////////////////
bool HandlePacketWorldCheck(struct UserData * User)
{
	if (User->Connection.PacketLength == sizeof(struct PacketWorldCheck))
	{
		if (WorldCheckIntegrity(User->Connection.IncomingPacket.WorldCheck.SceneIndex,
								User->Connection.IncomingPacket.WorldCheck.CheckSum))
		{
			// Get entities updated near to the user
			WorldGetUpdatedEntityList(


			ProtocolSendData(User, NETWORK_TYPE_LOG_OUT, NETWORK_CODE_LOG_OUT_ACCOUNT, NULL, 0);
		}
		else
		{


		// if valid, send world data (update)
		// if not, send download and then send update

		return true;
	}

	return false;
}
