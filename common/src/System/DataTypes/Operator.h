#ifndef SYSTEM_DATATYPES_OPERATOR_H
#define SYSTEM_DATATYPES_OPERATOR_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define OPERATOR_EQUAL			1 << 0
#define OPERATOR_LESS			1 << 1
#define OPERATOR_GREATER		1 << 2
#define OPERATOR_NOT_EQUAL		OPERATOR_LESS | OPERATOR_GREATER
#define OPERATOR_LESS_EQUAL		OPERATOR_LESS | OPERATOR_EQUAL
#define OPERATOR_GREATER_EQUAL	OPERATOR_GREATER | OPERATOR_EQUAL

////////////////////////////////////////////////////////////
// A comparison callback must return any type defined before
// If we have two complex structs nammed ComplexStructA
// and ComplexStructB, and we want to check if A is greater
// than B we can check returning value by this way:
//
// if (MyCompareCallback(ComplexStructA, ComplexStructB) & 
//	   OPERATOR_GREATER)
//	{
//		// ComplexStructA > ComplexStructB
//	}
////////////////////////////////////////////////////////////
typedef operator(*CompareCallback)(void*, void*);

#endif // SYSTEM_DATATYPES_OPERATOR_H