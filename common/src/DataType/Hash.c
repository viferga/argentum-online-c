/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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
#include <DataType/Hash.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Default hash function for a uint32 (pointer)
////////////////////////////////////////////////////////////
HashData HashCallbackUInt32Default(HashValueData Key);

////////////////////////////////////////////////////////////
/// SDBM hash function algorithm for strings
////////////////////////////////////////////////////////////
HashData HashCallbackStrSDBM(HashValueData Key);

////////////////////////////////////////////////////////////
/// DJB2 hash function algorithm for strings
////////////////////////////////////////////////////////////
HashData HashCallbackStrDJB2(HashValueData Key);

////////////////////////////////////////////////////////////
/// Alder32 hash function algorithm for strings
////////////////////////////////////////////////////////////
HashData HashCallbackStrAlder32(HashValueData Key);

////////////////////////////////////////////////////////////
/// Hash callback table definition
////////////////////////////////////////////////////////////
const struct HashCallbackTableType
{
	HashCallback Callback[HASH_CALLBACK_SIZE];
}
HashCallbackTable =
{
	ExprInit(Callback,
		ArrayInit(HASH_CALLBACK_UINT32_DEFAULT, &HashCallbackUInt32Default),
		ArrayInit(HASH_CALLBACK_STR_SDBM, &HashCallbackStrSDBM),
		ArrayInit(HASH_CALLBACK_STR_DJB2, &HashCallbackStrDJB2),
		ArrayInit(HASH_CALLBACK_STR_ADLER32, &HashCallbackStrAlder32),
	)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Get default hash function
////////////////////////////////////////////////////////////
HashCallback HashGetCallbackDefault()
{
	return &HashCallbackUInt32Default;
}

////////////////////////////////////////////////////////////
/// Get desired hash function
////////////////////////////////////////////////////////////
HashCallback HashGetCallback(HashCallbackId Id)
{
	if (Id < HASH_CALLBACK_SIZE)
	{
		return HashCallbackTable.Callback[Id];
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Default hash function for a uint32 (pointer)
////////////////////////////////////////////////////////////
HashData HashCallbackUInt32Default(HashValueData Key)
{
	HashData Address = (uint32)Key;

	return (HashData)((13 * Address) ^ (Address >> 15));
}

////////////////////////////////////////////////////////////
/// SDBM hash function algorithm for strings
////////////////////////////////////////////////////////////
HashData HashCallbackStrSDBM(HashValueData Key)
{
	uint8 * Word = (uint8 *)Key;
	HashData Address = 0;
	uinteger i;

	for (i = 0; Word[i] != NULLCHAR; ++i)
	{
		Address = (HashData)(Word[i] + (Address << 6) + (Address << 16) - Address);
	}

	return Address;
}

////////////////////////////////////////////////////////////
/// DJB2 hash function algorithm for strings
////////////////////////////////////////////////////////////
HashData HashCallbackStrDJB2(HashValueData Key)
{
	uint8 * Word = (uint8 *)Key;
	HashData Address = 0x1505;
	uinteger i;

	for (i = 0; Word[i] != NULLCHAR; ++i)
	{
		Address = (HashData)(((Address << 5) + Address) + Word[i]);
	}

	return Address;
}

////////////////////////////////////////////////////////////
/// Alder32 hash function algorithm for strings
////////////////////////////////////////////////////////////
HashData HashCallbackStrAlder32(HashValueData Key)
{
	uint8 * Word = (uint8 *)Key;
	HashData Address1 = 0x01, Address2 = 0x00;
	uinteger i;

	for (i = 0; Word[i] != NULLCHAR; ++i)
	{
		Address1 = (HashData)((Address1 + Word[i]) % 0xFFF1);
		Address2 = (HashData)((Address1 + Address2) % 0xFFF1);
	}

	return (HashData)((Address2 << 16) | Address1);
}
