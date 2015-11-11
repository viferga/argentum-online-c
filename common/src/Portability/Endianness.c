/////////////////////////////////////////////////////////////////////////////
//	Portability Library by Parra Studios
//
//	Copyright (C) 2009 - 2015 Vicente Ferrer Garcia <vic798@gmail.com>
//
//  A library designed to give support for creating cross-platform software,
//	taking into account multiple architectures, operative systems, compilers,
//	and standards, providing an abstraction layer over the low level when
//	developing portable software.
//
/////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Portability/Endianness.h>
#include <Portability/Casting.h>
#include <Memory/General.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define EndiannessSwap16(Value, Suffix) \
	((((Value) << 8) & Suffix(0xFF00)) | \
	(((Value) >> 8) & Suffix(0x00FF)))

#define EndiannessSwap32(Value, Suffix) \
	(((Value) << 24) & Suffix(0xFF000000))| \
	(((Value) >> 24) & Suffix(0x000000FF)) | \
	(((Value) >> 8) & Suffix(0x0000FF00)) | \
	(((Value) << 8) & Suffix(0x00FF0000))

#define EndiannessSwap64(Value, Suffix) \
	(((Value) << 56) & Suffix(0xFF00000000000000)) | \
	(((Value) >> 56) & Suffix(0x00000000000000FF)) | \
	(((Value) << 40) & Suffix(0x00FF000000000000)) | \
	(((Value) >> 40) & Suffix(0x000000000000FF00)) | \
	(((Value) << 24) & Suffix(0x0000FF0000000000)) | \
	(((Value) >> 24) & Suffix(0x0000000000FF0000)) | \
	(((Value) << 8) & Suffix(0x000000FF00000000)) | \
	(((Value) >> 8) & Suffix(0x00000000FF000000))

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct EndianCallbackTableType
{
	//< 16-bit integer types (little endian)
	int16 (*EndianLittleInt16)(int16);
	uint16 (*EndianLittleUInt16)(uint16);

	//< 32-bit integer types (little endian)
	int32 (*EndianLittleInt32)(int32);
	uint32 (*EndianLittleUInt32)(uint32);

	//< 64-bit integer types (little endian)
	int64 (*EndianLittleInt64)(int64);
	uint64 (*EndianLittleUInt64)(uint64);

	//< Floating point types (little endian)
	float32 (*EndianLittleFloat32)(float32);
	float64 (*EndianLittleFloat64)(float64);
	
	//< 16-bit integer types (big endian)
	int16 (*EndianBigInt16)(int16);
	uint16 (*EndianBigUInt16)(uint16);

	//< 32-bit integer types (big endian)
	int32 (*EndianBigInt32)(int32);
	uint32 (*EndianBigUInt32)(uint32);

	//< 64-bit integer types (big endian)
	int64 (*EndianBigInt64)(int64);
	uint64 (*EndianBigUInt64)(uint64);

	//< Floating point types (big endian)
	float32 (*EndianBigFloat32)(float32);
	float64 (*EndianBigFloat64)(float64);
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Retreive the endianness type in run-time
////////////////////////////////////////////////////////////
EndianType EndiannessGetType()
{
	EndianType Value;
	uint8 * ValuePointer = (uint8 *)&Value;
	uint8 Buffer[sizeof(EndianType)];

	// Initialize pattern for endianness detection
	Buffer[0] = 0xAA;
	Buffer[1] = 0xBB;
	Buffer[2] = 0xCC;
	Buffer[3] = 0xDD;

	// Copy buffer into endian type (32-bit integer)
	MemoryCopy(ValuePointer, Buffer, sizeof(EndianType));

	// Check endianness correlation with compile-time detection
	if (Value == ENDIAN_TYPE)
	{
		return Value;
	}

	return ENDIAN_UNKNOWN;
}

////////////////////////////////////////////////////////////
/// Swap signed 16-bit integer
////////////////////////////////////////////////////////////
int16 EndiannessSwap16Signed(int16 Value)
{
	return EndiannessSwap16(Value, INT16_SUFFIX);
}

////////////////////////////////////////////////////////////
/// Swap unsigned 16-bit integer
////////////////////////////////////////////////////////////
uint16 EndiannessSwap16Unsigned(uint16 Value)
{
	return EndiannessSwap16(Value, UINT16_SUFFIX);
}

////////////////////////////////////////////////////////////
/// Swap signed 32-bit integer
////////////////////////////////////////////////////////////
int32 EndiannessSwap32Signed(int32 Value)
{
	return EndiannessSwap32(Value, INT32_SUFFIX);
}

////////////////////////////////////////////////////////////
/// Swap unsigned 32-bit integer
////////////////////////////////////////////////////////////
uint32 EndiannessSwap32Unsigned(uint32 Value)
{
	return EndiannessSwap32(Value, UINT32_SUFFIX);
}

////////////////////////////////////////////////////////////
/// Swap signed 64-bit integer
////////////////////////////////////////////////////////////
int64 EndiannessSwap64Signed(int64 Value)
{
	return EndiannessSwap64(Value, INT64_SUFFIX);
}

////////////////////////////////////////////////////////////
/// Swap unsigned 64-bit integer
////////////////////////////////////////////////////////////
uint64 EndiannessSwap64Unsigned(uint64 Value)
{
	return EndiannessSwap64(Value, UINT64_SUFFIX);
}

////////////////////////////////////////////////////////////
/// Swap floating point 32-bit precision
////////////////////////////////////////////////////////////
float32 EndiannessSwap32Floating(float32 Value)
{
	uint32 ReinterpretFloatToUInt = CastReinterpret32FloatUInt(Value);
	uint8 * UIntPointer = (uint8 *)&ReinterpretFloatToUInt;
	uint8 * FloatPointer = (uint8 *)&Value;

	ReinterpretFloatToUInt = EndiannessSwap32(ReinterpretFloatToUInt, UINT32_SUFFIX);

	// Reinterpret safely the integer into float without
	// violating strict aliasing and type-pruned rules
	MemoryCopy(FloatPointer, UIntPointer, sizeof(float32));

	// Return float value swapped
	return Value;
}

////////////////////////////////////////////////////////////
/// Swap floating point 64-bit precision
////////////////////////////////////////////////////////////
float64 EndiannessSwap64Floating(float64 Value)
{
	uint64 ReinterpretFloatToUInt = CastReinterpret64FloatUInt(Value);
	uint8 * UIntPointer = (uint8 *)&ReinterpretFloatToUInt;
	uint8 * FloatPointer = (uint8 *)&Value;

	ReinterpretFloatToUInt = EndiannessSwap64(ReinterpretFloatToUInt, UINT64_SUFFIX);

	// Reinterpret safely the integer into float without
	// violating strict aliasing and type-pruned rules
	MemoryCopy(FloatPointer, UIntPointer, sizeof(float64));

	// Return float value swapped
	return Value;
}

////////////////////////////////////////////////////////////
/// Retreive the endian conversion table
////////////////////////////////////////////////////////////
static struct EndianCallbackTableType * EndiannessCallback()
{
	static struct EndianCallbackTableType CallbackTable = {

		#if (ENDIAN_TYPE == ENDIAN_LITTLE)

			TypeInit(EndianLittleInt16, NULL),
			TypeInit(EndianLittleUInt16, NULL),
			TypeInit(EndianLittleInt32, NULL),
			TypeInit(EndianLittleUInt32, NULL),
			TypeInit(EndianLittleInt64, NULL),
			TypeInit(EndianLittleUInt64, NULL),
			TypeInit(EndianLittleFloat32, NULL),
			TypeInit(EndianLittleFloat64, NULL),

			TypeInit(EndianBigInt16, &EndiannessSwap16Signed),
			TypeInit(EndianBigUInt16, &EndiannessSwap16Unsigned),
			TypeInit(EndianBigInt32, &EndiannessSwap32Signed),
			TypeInit(EndianBigUInt32, &EndiannessSwap32Unsigned),
			TypeInit(EndianBigInt64, &EndiannessSwap64Signed),
			TypeInit(EndianBigUInt64, &EndiannessSwap64Unsigned),
			TypeInit(EndianBigFloat32, &EndiannessSwap32Floating),
			TypeInit(EndianBigFloat64, &EndiannessSwap64Floating)

		#elif (ENDIAN_TYPE == ENDIAN_BIG)

			TypeInit(EndianLittleInt16, &EndiannessSwap16Signed),
			TypeInit(EndianLittleUInt16, &EndiannessSwap16Unsigned),
			TypeInit(EndianLittleInt32, &EndiannessSwap32Signed),
			TypeInit(EndianLittleUInt32, &EndiannessSwap32Unsigned),
			TypeInit(EndianLittleInt64, &EndiannessSwap64Signed),
			TypeInit(EndianLittleUInt64, &EndiannessSwap64Unsigned),
			TypeInit(EndianLittleFloat32, &EndiannessSwap32Floating),
			TypeInit(EndianLittleFloat64, &EndiannessSwap64Floating)

			TypeInit(EndianBigInt16, NULL),
			TypeInit(EndianBigUInt16, NULL),
			TypeInit(EndianBigInt32, NULL),
			TypeInit(EndianBigUInt32, NULL),
			TypeInit(EndianBigInt64, NULL),
			TypeInit(EndianBigUInt64, NULL),
			TypeInit(EndianBigFloat32, NULL),
			TypeInit(EndianBigFloat64, NULL)

		#else

			// TODO: Implement other endian conversions

			TypeInit(EndianLittleInt16, NULL),
			TypeInit(EndianLittleUInt16, NULL),
			TypeInit(EndianLittleInt32, NULL),
			TypeInit(EndianLittleUInt32, NULL),
			TypeInit(EndianLittleInt64, NULL),
			TypeInit(EndianLittleUInt64, NULL),
			TypeInit(EndianLittleFloat32, NULL),
			TypeInit(EndianLittleFloat64, NULL),

			TypeInit(EndianBigInt16, NULL),
			TypeInit(EndianBigUInt16, NULL),
			TypeInit(EndianBigInt32, NULL),
			TypeInit(EndianBigUInt32, NULL),
			TypeInit(EndianBigInt64, NULL),
			TypeInit(EndianBigUInt64, NULL),
			TypeInit(EndianBigFloat32, NULL),
			TypeInit(EndianBigFloat64, NULL)

		#endif

	};

	return &CallbackTable;
}

////////////////////////////////////////////////////////////
/// Convert 16-bit signed integer from host to little-endian
////////////////////////////////////////////////////////////
int16 EndiannessLittleInt16(int16 Value)
{
	if (EndiannessCallback()->EndianLittleInt16)
	{
		return EndiannessCallback()->EndianLittleInt16(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 16-bit unsigned integer from host to little-endian
////////////////////////////////////////////////////////////
uint16 EndiannessLittleUInt16(uint16 Value)
{
	if (EndiannessCallback()->EndianLittleUInt16)
	{
		return EndiannessCallback()->EndianLittleUInt16(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 32-bit signed integer from host to little-endian
////////////////////////////////////////////////////////////
int32 EndiannessLittleInt32(int32 Value)
{
	if (EndiannessCallback()->EndianLittleInt32)
	{
		return EndiannessCallback()->EndianLittleInt32(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 32-bit unsigned integer from host to little-endian
////////////////////////////////////////////////////////////
uint32 EndiannessLittleUInt32(uint32 Value)
{
	if (EndiannessCallback()->EndianLittleUInt32)
	{
		return EndiannessCallback()->EndianLittleUInt32(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 64-bit signed integer from host to little-endian
////////////////////////////////////////////////////////////
int64 EndiannessLittleInt64(int64 Value)
{
	if (EndiannessCallback()->EndianLittleInt64)
	{
		return EndiannessCallback()->EndianLittleInt64(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 64-bit unsigned integer from host to little-endian
////////////////////////////////////////////////////////////
uint64 EndiannessLittleUInt64(uint64 Value)
{
	if (EndiannessCallback()->EndianLittleUInt64)
	{
		return EndiannessCallback()->EndianLittleUInt64(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 32-bit floating point from host to little-endian
////////////////////////////////////////////////////////////
float32 EndiannessLittleFloat32(float32 Value)
{
	if (EndiannessCallback()->EndianLittleFloat32)
	{
		return EndiannessCallback()->EndianLittleFloat32(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 64-bit floating point from host to little-endian
////////////////////////////////////////////////////////////
float64 EndiannessLittleFloat64(float64 Value)
{
	if (EndiannessCallback()->EndianLittleFloat64)
	{
		return EndiannessCallback()->EndianLittleFloat64(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 16-bit signed integer from host to big-endian
////////////////////////////////////////////////////////////
int16 EndiannessBigInt16(int16 Value)
{
	if (EndiannessCallback()->EndianBigInt16)
	{
		return EndiannessCallback()->EndianBigInt16(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 16-bit unsigned integer from host to big-endian
////////////////////////////////////////////////////////////
uint16 EndiannessBigUInt16(uint16 Value)
{
	if (EndiannessCallback()->EndianBigUInt16)
	{
		return EndiannessCallback()->EndianBigUInt16(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 32-bit signed integer from host to big-endian
////////////////////////////////////////////////////////////
int32 EndiannessBigInt32(int32 Value)
{
	if (EndiannessCallback()->EndianBigInt32)
	{
		return EndiannessCallback()->EndianBigInt32(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 32-bit unsigned integer from host to big-endian
////////////////////////////////////////////////////////////
uint32 EndiannessBigUInt32(uint32 Value)
{
	if (EndiannessCallback()->EndianBigUInt32)
	{
		return EndiannessCallback()->EndianBigUInt32(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 64-bit signed integer from host to big-endian
////////////////////////////////////////////////////////////
int64 EndiannessBigInt64(int64 Value)
{
	if (EndiannessCallback()->EndianBigInt64)
	{
		return EndiannessCallback()->EndianBigInt64(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 64-bit unsigned integer from host to big-endian
////////////////////////////////////////////////////////////
uint64 EndiannessBigUInt64(uint64 Value)
{
	if (EndiannessCallback()->EndianBigUInt64)
	{
		return EndiannessCallback()->EndianBigUInt64(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 32-bit floating point from host to big-endian
////////////////////////////////////////////////////////////
float32 EndiannessBigFloat32(float32 Value)
{
	if (EndiannessCallback()->EndianBigFloat32)
	{
		return EndiannessCallback()->EndianBigFloat32(Value);
	}

	return Value;
}

////////////////////////////////////////////////////////////
/// Convert 64-bit floating point from host to big-endian
////////////////////////////////////////////////////////////
float64 EndiannessBigFloat64(float64 Value)
{
	if (EndiannessCallback()->EndianBigFloat64)
	{
		return EndiannessCallback()->EndianBigFloat64(Value);
	}

	return Value;
}
