#ifndef SYSTEM_DATATYPES_BITESET_H
#define SYSTEM_DATATYPES_BITESET_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////
struct BitSetType
{
	uint32	BitCount;
	uint32	ByteCount;
	uint8 * Bits;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct BitSetType * BitSetCreate(uint32 BitsCount);

void BitSetDestroy(struct BitSetType * BitSet);

bool BitSetInitialize(struct BitSetType * BitSet, uint32 BitsCount);

void BitSetReset(struct BitSetType * BitSet);

bool BitSetIsNull(struct BitSetType * BitSet);

void BitSetClear(struct BitSetType * BitSet, uint32 BitIndex);

bool BitSetIsSet(struct BitSetType * BitSet, uint32 BitIndex);

void BitSetAdd(struct BitSetType * BitSet, uint32 BitIndex);

void BitSetAnd(struct BitSetType * Result, struct BitSetType * Left, struct BitSetType * Right);

void BitSetOr(struct BitSetType * Result, struct BitSetType * Left, struct BitSetType * Right);

void BitSetXor(struct BitSetType * Result, struct BitSetType * Left, struct BitSetType * Right);

#endif // SYSTEM_DATATYPES_BITESET_H