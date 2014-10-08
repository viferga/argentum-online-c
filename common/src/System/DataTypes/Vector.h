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

#ifndef SYSTEM_DATATYPES_VECTOR_H
#define SYSTEM_DATATYPES_VECTOR_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define VECTOR_CAPACITY_INCREMENT	2	//< Capacity increment
#define VECTOR_CAPACITY_MIN			16	//< Minimum capacity
#define VECTOR_CAPACITY_MIN_USED	8	//< Max unused capacity since free memory

////////////////////////////////////////////////////////////
// Data structure
////////////////////////////////////////////////////////////

// The variables of the structure can not be accessed directly,
// you may use the functions over the Vector type to access the data.
struct VectorType
{
	uinteger	TypeSize;
	uinteger	Capacity;
    uinteger	Size;
    void *		Data;
};

typedef struct VectorType * Vector;

////////////////////////////////////////////////////////////
// Function prototypes
////////////////////////////////////////////////////////////

static inline Vector VectorNew(uinteger TypeSize);
static inline Vector VectorNewReserve(uinteger Size, uinteger TypeSize);
static inline void VectorDestroy(Vector v);
static inline void VectorReserve(Vector v, uinteger Capacity);
static inline void VectorResize(Vector v, uinteger Size);
static inline void VectorClear(Vector v);
//macro: Vector VectorNewT(typename Type);
//macro: Vector VectorNewReserveT(Size, typename Type);

static inline uinteger VectorCapacity(Vector v);
static inline uinteger VectorSize(Vector v);
static inline uinteger VectorEmpty(Vector v);

static inline void * VectorFront(Vector v);
static inline void * VectorBack(Vector v);
static inline void * VectorAt(Vector v, uinteger Position);
static inline void VectorSet(Vector v, uinteger Position, void * Element);
//macro: Type& VectorFrontT(Vector v, typename Type);
//macro: Type& VectorBackT(Vector v, typename Type);
//macro: Type& VectorAtT(Vector v, uinteger Position, typename Type);
//macro: void VectorSetV(Vector v, uinteger Position, Type Variable);
//macro: void VectorSetC(Vector v, uinteger Position, const Type Constant, typename Type);

static inline void VectorPushBackEmpty(Vector v);
static inline void VectorPushBack(Vector v, void * Element);
static inline void VectorPopBack(Vector v);
//macro: void VectorPushBackV(Vector v, Type Variable);
//macro: void VectorPushBackC(Vector v, const Type Constant, typename Type);

static inline void VectorPushFrontEmpty(Vector v);
static inline void VectorPushFront(Vector v, void * Element);
static inline void VectorPopFront(Vector v);
//macro: void VectorPushFrontV(Vector v, Type Variable);
//macro: void VectorPushFrontC(Vector v, const Type Constant, typename Type);

static inline void VectorInsertEmpty(Vector v, uinteger Position);
static inline void VectorInsert(Vector v, uinteger Position, void * Element);
static inline void VectorErase(Vector v, uinteger Position);
//macro: void VectorInsertV(Vector v, uinteger Position, Type Variable);
//macro: void VectorInsertC(Vector v, uinteger Position, const Type Constant, typename Type);

////////////////////////////////////////////////////////////
// Helper macros
////////////////////////////////////////////////////////////
#define VectorTypeFatalError(Error) do { /* ... */ } while (0)
#define VectorTypeDataPosbytes(v, Bytes) ((void*) (((char*)v->Data) + (Bytes)))

////////////////////////////////////////////////////////////
// Public macros
////////////////////////////////////////////////////////////

// Creates a new vector to content elements of type 'Type'
#define VectorNewT(Type) \
    VectorNew(sizeof(Type))
// Creates a new vector of size 'Size' to content elemenents of type 'Type'
#define VectorNewReserveT(Size, Type) \
    VectorNewReserve(Size, sizeof(Type))

// Returns a reference to a object of type 'Type'
//   (Change this objects will change the objects in the vector)
#define VectorFrontT(v, Type) \
    (*((Type*) VectorFront(v)))
#define VectorBackT(v, Type) \
    (*((Type*) VectorBack(v)))
#define VectorAtT(v, Position, Type) \
    (*((Type*) VectorAt(v, Position)))

// Adds objects to a vector
//   ('Variable' have to be a variable name, not a constant)
#define VectorSetV(v, Position, Variable) \
    VectorSet(v, Position, &Variable);
#define VectorPushBackV(v, Variable) \
    VectorPushBack(v, &Variable);
#define VectorPushFrontV(v, Variable) \
    VectorPushFront(v, &Variable);
#define VectorInsertV(v, Position, Variable) \
    VectorInsert(v, Position, &Variable);

#define VectorSetC(v, Position, Constant, Type) \
    do { Type cnst = Constant; \
        VectorSet(v, Position, &cnst); } while (0)
#define VectorPushBackC(v, Constant, Type) \
    do { Type cnst = Constant; \
        VectorPushBack(v, &cnst); } while (0)
#define VectorPushFrontC(v, Constant, Type) \
    do { Type cnst = Constant; \
        VectorPushFront(v, &cnst); } while (0)
#define VectorInsertC(v, Position, Constant, Type) \
    do { Type cnst = Constant; \
        VectorInsert(v, Position, &cnst); } while (0)

////////////////////////////////////////////////////////////
// Public functions
////////////////////////////////////////////////////////////

// Creates a vector whose elements have size 'TypeSize'
static inline Vector VectorNew(uinteger TypeSize) 
{
    Vector v = (Vector)MemoryAllocate(sizeof(struct VectorType));

    if (v == NULL) 
    {
		// Handle error
		VectorTypeFatalError("Vector allocation error");
		return NULL;
    }

    v->TypeSize = TypeSize;
    v->Capacity = VECTOR_CAPACITY_MIN;
    v->Size = 0;
    v->Data = MemoryAllocate(v->Capacity * v->TypeSize);

    if (v->Data == NULL) 
    {
		// Handle error
		VectorTypeFatalError("Vector allocation error");
		return NULL;
    }

    return v;
}

// Creates a vector with 'Size' elements that have size 'TypeSize'
static inline Vector VectorNewReserve(uinteger Size, uinteger TypeSize) 
{
    Vector v = (Vector) MemoryAllocate(sizeof(struct VectorType));

    if (v == NULL) 
    {
		// Handle error
		VectorTypeFatalError("Vector allocation error");
		return NULL;
    }

    v->TypeSize = TypeSize;
    v->Capacity = (Size < VECTOR_CAPACITY_MIN) ? VECTOR_CAPACITY_MIN : Size;
    v->Size = Size;
    v->Data = MemoryAllocate(v->Capacity * v->TypeSize);

    if (v->Data == NULL) 
    {
		// Handle error

		return NULL;
    }

    return v;
}

// Free all the memory
//   After that te object is unusable
//   Ddon't apply the function twice over the same object
static inline void VectorDestroy(Vector v) 
{
    MemoryDeallocate(v->Data);
    MemoryDeallocate(v);
}

// Request a change in the capacity
static inline void VectorReserve(Vector v, uinteger Capacity) 
{
    if (Capacity < v->Size) 
        v->Size = Capacity;
    if (Capacity < VECTOR_CAPACITY_MIN) 
        Capacity = VECTOR_CAPACITY_MIN;
    if (Capacity != v->Capacity) 
    {
        register void *newData = MemoryReallocate(v->Data, Capacity * v->TypeSize);
        if (newData == NULL) 
        {
			// Handle error
			VectorTypeFatalError("Vector allocation error");

			return;
        }
        v->Data = newData;
    }
    v->Capacity = Capacity;
}

// Resizes the container so that it contains 'Size' elements
static inline void VectorResize(Vector v, uinteger Size) 
{
    if (v->Capacity < Size) 
        VectorReserve(v, Size);
    v->Size = Size;
    if (v->Size < v->Capacity/VECTOR_CAPACITY_MIN_USED)
        VectorReserve(v, v->Size * VECTOR_CAPACITY_INCREMENT);
}

// Deletes all the objects and set size to 0
//   (Decrements the allocated memory if necesary)
static inline void VectorClear(Vector v) 
{
    VectorResize(v, 0);
}

// Returns the amount of objects that can store with the actual allocated memory
static inline uinteger VectorCapacity(Vector v) 
{
    return v->Capacity;
}

// Returns the amount of object in the v
static inline uinteger VectorSize(Vector v) 
{
    return v->Size;
}

// Returns true if the vector if empty (size is 0)
static inline uinteger VectorEmpty(Vector v) 
{
    return v->Size == 0;
}

// Returns a pointer to the first object
static inline void* VectorFront(Vector v) 
{
    return v->Data;
}

// Returns a pointer to the last object
static inline void* VectorBack(Vector v) 
{
    return VectorTypeDataPosbytes(v, (v->Size - 1) * v->TypeSize);
}

// Return a pointer to the object in the position 'Position'
//   [ 0 <= Position <= VectorSize(v)-1 ]
static inline void* VectorAt(Vector v, uinteger Position) {
    return VectorTypeDataPosbytes(v, Position * v->TypeSize);
}

// Sets the object in the position 'Position' to the same of the object pointed by 'Element'
static inline void VectorSet(Vector v, uinteger Position, void * Element) 
{
    MemoryCopy(VectorTypeDataPosbytes(v, Position * v->TypeSize), Element, v->TypeSize);
}

// Adds an object to the end of the vector whithout initializing them
//   (Increments the allocated memory if necesary)
//   (The new element could contain garbage)
static inline void VectorPushBackEmpty(Vector v) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    ++v->Size;
}

// Adds an object to the end of the vector
//   (Increments the allocated memory if necesary)
static inline void VectorPushBack(Vector v, void * Element) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    MemoryCopy(VectorTypeDataPosbytes(v, v->Size * v->TypeSize), Element, v->TypeSize);
    ++v->Size;
}

// Deletes the last object of the vector
//   (Decrements the allocated memory if necesary)
static inline void VectorPopBack(Vector v) 
{
    if (v->Size > 0)
    {
        --v->Size;
        if (v->Capacity / VECTOR_CAPACITY_MIN_USED < v->Size) 
            VectorReserve(v, v->Size * VECTOR_CAPACITY_INCREMENT);
    }
}

// Adds an object in the first position whithout initializing them
//   (Increments the allocated memory if necesary)
//   (The new element could contain garbage)
static inline void VectorPushFrontEmpty(Vector v) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    MemoryMove(VectorTypeDataPosbytes(v, v->TypeSize), v->Data, v->Size * v->TypeSize);
    ++v->Size;
}

// Adds an object in the first position
//   (Increments the allocated memory if necesary)
static inline void VectorPushFront(Vector v, void * Element) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    MemoryMove(VectorTypeDataPosbytes(v, v->TypeSize), v->Data, v->Size * v->TypeSize);
    MemoryCopy(v->Data, Element, v->TypeSize);
    ++v->Size;
}

// Deletes the first object
//   (Decrements the allocated memory if necesary)
static inline void VectorPopFront(Vector v) 
{
    if (v->Size > 0)
    {
        --v->Size;
        MemoryMove(v->Data, VectorTypeDataPosbytes(v, v->TypeSize), v->Size * v->TypeSize);
        if (v->Capacity / VECTOR_CAPACITY_MIN_USED < v->Size) 
            VectorReserve(v, v->Size * VECTOR_CAPACITY_INCREMENT);
    }
}

// Adds an object in the position 'Position' whithout initializing them
//   [ 0 <= pos <= VectorSize(v)-1 ]
//   The objects in position 'Position' and upper will be moved
//   (Increments the allocated memory if necesary)
//   (The new element could contain garbage)
static inline void VectorInsertEmpty(Vector v, uinteger Position) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    if (Position < v->Size)
    {
        MemoryMove(VectorTypeDataPosbytes(v, Position * v->TypeSize), 
                VectorTypeDataPosbytes(v, (Position+1) * v->TypeSize), 
                (v->Size - Position) * v->TypeSize);
    }
    ++v->Size;
}

// Adds an object in the position 'Position'
//   [ 0 <= Position <= VectorSize(v)-1 ]
//   The objects in position 'Position' and upper will be moved
//   (Increments the allocated memory if necesary)
static inline void VectorInsert(Vector v, uinteger Position, void * Element) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    if (Position >= v->Size)
    {
        MemoryCopy(VectorTypeDataPosbytes(v, v->Size * v->TypeSize), Element, v->TypeSize);
    }
    else
    {
        MemoryMove(VectorTypeDataPosbytes(v, Position * v->TypeSize), 
                VectorTypeDataPosbytes(v, (Position+1) * v->TypeSize), 
                (v->Size - Position) * v->TypeSize);
        MemoryCopy(VectorTypeDataPosbytes(v, Position * v->TypeSize), Element, v->TypeSize);
    }
    ++v->Size;
}

// Deletes an object in the position Position
//   (Decrements the allocated memory if necesary)
static inline void VectorErase(Vector v, uinteger Position) 
{
    if (Position < v->Size)
    {
        if (Position < v->Size - 1)
            MemoryMove(VectorTypeDataPosbytes(v, Position * v->TypeSize), 
                    VectorTypeDataPosbytes(v, (Position+1) * v->TypeSize), 
                    (v->Size - Position - 1) * v->TypeSize);
        --v->Size;
        if (v->Capacity / VECTOR_CAPACITY_MIN_USED < v->Size) 
            VectorReserve(v, v->Size * VECTOR_CAPACITY_INCREMENT);
    }
}

#endif // SYSTEM_DATATYPES_VECTOR_H
