////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <System/DataTypes/Bitset.h>
#include <System/Memory/General.h>

struct BitSetType * BitSetCreate(uint32 BitsCount)
{
	struct BitSetType * BitSet = (struct BitSetType*)Allocate(sizeof(struct BitSetType));

	if (BitSet)
	{
		BitSet->BitCount = 0;
		BitSet->ByteCount = 0;
		BitSet->Bits = NULL;

		return BitSet;
	}

	return NULL;
}

void BitSetDestroy(struct BitSetType * BitSet)
{
	if (BitSet)
	{
		Deallocate(BitSet->Bits);
		Deallocate(BitSet);
	}
}

bool BitSetInitialize(struct BitSetType * BitSet, uint32 BitsCount)
{
	Deallocate(BitSet->Bits);

	BitSet->BitCount = BitsCount;
	BitSet->ByteCount = (BitsCount >> 3) + 1;
	BitSet->Bits = (uint8*)Allocate(sizeof(uint8) * BitSet->ByteCount);

	if (BitSet->Bits)
	{
		BitSetReset(BitSet);
		return true;
	}

	return false;
}

void BitSetReset(struct BitSetType * BitSet)
{
	uint32 i;

	for (i = 0; i < BitSet->ByteCount; i++)
	{
		BitSet->Bits[i] = 0x00;
	}
}

bool BitSetIsNull(struct BitSetType * BitSet)
{
	uint32 i;

	for (i = 0; i < BitSet->ByteCount; i++)
	{
		if (BitSet->Bits[i] != 0x00)
		{
			return false;
		}
	}

	return true;
}

void BitSetClear(struct BitSetType * BitSet, uint32 BitIndex)
{
	if (BitIndex < BitSet->BitCount)
		BitSet->Bits[BitIndex >> 3] &= ~(1 << (BitIndex & 7));
}

bool BitSetIsSet(struct BitSetType * BitSet, uint32 BitIndex)
{
	if (BitIndex < BitSet->BitCount && (BitSet->Bits[BitIndex >> 3] & (1 << (BitIndex & 7))) != 0x00)
		return true;

	return false;
}

void BitSetAdd(struct BitSetType * BitSet, uint32 BitIndex)
{
	if (BitIndex < BitSet->BitCount)
		BitSet->Bits[BitIndex >> 3] |= 1 << (BitIndex & 7);
}

void BitSetAnd(struct BitSetType * Result, struct BitSetType * Left, struct BitSetType * Right)
{
	uint32 i;

	if (Right->BitCount != Left->BitCount)
	{
		return;
	}

	if (Result->BitCount != Left->BitCount)
	{
		BitSetInitialize(Result, Left->BitCount);
	}
	else
	{
		BitSetReset(Result);
	}

	for (i = 0; i < Left->ByteCount; i++)
	{
		Result->Bits[i] = Left->Bits[i] & Right->Bits[i];
	}
}

void BitSetOr(struct BitSetType * Result, struct BitSetType * Left, struct BitSetType * Right)
{
	uint32 i;

	if (Right->BitCount != Left->BitCount)
	{
		return;
	}

	if (Result->BitCount != Left->BitCount)
	{
		BitSetInitialize(Result, Left->BitCount);
	}
	else
	{
		BitSetReset(Result);
	}

	for (i = 0; i < Left->ByteCount; i++)
	{
		Result->Bits[i] = Left->Bits[i] | Right->Bits[i];
	}
}

void BitSetXor(struct BitSetType * Result, struct BitSetType * Left, struct BitSetType * Right)
{
	uint32 i;

	if (Right->BitCount != Left->BitCount)
	{
		return;
	}

	if (Result->BitCount != Left->BitCount)
	{
		BitSetInitialize(Result, Left->BitCount);
	}
	else
	{
		BitSetReset(Result);
	}

	for (i = 0; i < Left->ByteCount; i++)
	{
		Result->Bits[i] = Left->Bits[i] ^ Right->Bits[i];
	}
}