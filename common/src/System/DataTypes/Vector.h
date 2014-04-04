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

static inline void* VectorFront(Vector v);
static inline void* VectorBack(Vector v);
static inline void* VectorAt(Vector v, uinteger pos);
static inline void VectorSet(Vector v, uinteger pos, void *element);
//macro: Type& VectorFrontT(Vector v, typename Type);
//macro: Type& VectorBackT(Vector v, typename Type);
//macro: Type& VectorAtT(Vector v, uinteger pos, typename Type);
//macro: void VectorSetV(Vector v, uinteger pos, Type variable);
//macro: void VectorSetC(Vector v, uinteger pos, const Type constant, typename Type);

static inline void VectorPushBackEmpty(Vector v);
static inline void VectorPushBack(Vector v, void *element);
static inline void VectorPopBack(Vector v);
//macro: void VectorPushBackV(Vector v, Type variable);
//macro: void VectorPushBackC(Vector v, const Type constant, typename Type);

static inline void VectorPushFrontEmpty(Vector v);
static inline void VectorPushFront(Vector v, void *element);
static inline void VectorPopFront(Vector v);
//macro: void VectorPushFrontV(Vector v, Type variable);
//macro: void VectorPushFrontC(Vector v, const Type constant, typename Type);

static inline void VectorInsertEmpty(Vector v, uinteger pos);
static inline void VectorInsert(Vector v, uinteger pos, void *element);
static inline void VectorErase(Vector v, uinteger pos);
//macro: void VectorInsertV(Vector v, uinteger pos, Type variable);
//macro: void VectorInsertC(Vector v, uinteger pos, const Type constant, typename Type);



////////////////////////////////////////////////////////////
// Helper macros
////////////////////////////////////////////////////////////

#define VectorTypeFatalError(err) do { /* ... */ } while (0)

#define VectorTypeDataPosbytes(v, bytes) ((void*) (((char*)v->Data) + (bytes)))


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
#define VectorAtT(v, pos, Type) \
    (*((Type*) VectorAt(v, pos)))

// Adds objects to a vector
//   ('variable' have to be a variable name, not a constant)
#define VectorSetV(v, pos, variable) \
    VectorSet(v, pos, &variable);
#define VectorPushBackV(v, variable) \
    VectorPushBack(v, &variable);
#define VectorPushFrontV(v, variable) \
    VectorPushFront(v, &variable);
#define VectorInsertV(v, pos, variable) \
    VectorInsert(v, pos, &variable);

#define VectorSetC(v, pos, constant, Type) \
    do { Type cnst = constant; \
        VectorSet(v, pos, &cnst); } while (0)
#define VectorPushBackC(v, constant, Type) \
    do { Type cnst = constant; \
        VectorPushBack(v, &cnst); } while (0)
#define VectorPushFrontC(v, constant, Type) \
    do { Type cnst = constant; \
        VectorPushFront(v, &cnst); } while (0)
#define VectorInsertC(v, pos, constant, Type) \
    do { Type cnst = constant; \
        VectorInsert(v, pos, &cnst); } while (0)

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
        register void *newData = realloc(v->Data, Capacity * v->TypeSize);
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

// Returns the amount of objects that can store with te actual allocated memory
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

// Return a pointer to the object in the position 'pos'
//   [ 0 <= pos <= VectorSize(v)-1 ]
static inline void* VectorAt(Vector v, uinteger pos) {
    return VectorTypeDataPosbytes(v, pos * v->TypeSize);
}

// Sets the object in the position 'pos' to the same of the object pointed by 'element'
static inline void VectorSet(Vector v, uinteger pos, void *element) 
{
    MemoryCopy(VectorTypeDataPosbytes(v, pos * v->TypeSize), element, v->TypeSize);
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
static inline void VectorPushBack(Vector v, void *element) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    MemoryCopy(VectorTypeDataPosbytes(v, v->Size * v->TypeSize), element, v->TypeSize);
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
static inline void VectorPushFront(Vector v, void *element) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    MemoryMove(VectorTypeDataPosbytes(v, v->TypeSize), v->Data, v->Size * v->TypeSize);
    MemoryCopy(v->Data, element, v->TypeSize);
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

// Adds an object in the position 'pos' whithout initializing them
//   [ 0 <= pos <= VectorSize(v)-1 ]
//   The objects in position 'pos' and upper will be moved
//   (Increments the allocated memory if necesary)
//   (The new element could contain garbage)
static inline void VectorInsertEmpty(Vector v, uinteger pos) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    if (pos < v->Size)
    {
        MemoryMove(VectorTypeDataPosbytes(v, pos * v->TypeSize), 
                VectorTypeDataPosbytes(v, (pos+1) * v->TypeSize), 
                (v->Size - pos) * v->TypeSize);
    }
    ++v->Size;
}

// Adds an object in the position 'pos'
//   [ 0 <= pos <= VectorSize(v)-1 ]
//   The objects in position 'pos' and upper will be moved
//   (Increments the allocated memory if necesary)
static inline void VectorInsert(Vector v, uinteger pos, void *element) 
{
    if (v->Size == v->Capacity) 
        VectorReserve(v, v->Capacity * VECTOR_CAPACITY_INCREMENT);
    if (pos >= v->Size)
    {
        MemoryCopy(VectorTypeDataPosbytes(v, v->Size * v->TypeSize), element, v->TypeSize);
    }
    else
    {
        MemoryMove(VectorTypeDataPosbytes(v, pos * v->TypeSize), 
                VectorTypeDataPosbytes(v, (pos+1) * v->TypeSize), 
                (v->Size - pos) * v->TypeSize);
        MemoryCopy(VectorTypeDataPosbytes(v, pos * v->TypeSize), element, v->TypeSize);
    }
    ++v->Size;
}

// Deletes an object in the position pos
//   (Decrements the allocated memory if necesary)
static inline void VectorErase(Vector v, uinteger pos) 
{
    if (pos < v->Size)
    {
        if (pos < v->Size - 1)
            MemoryMove(VectorTypeDataPosbytes(v, pos * v->TypeSize), 
                    VectorTypeDataPosbytes(v, (pos+1) * v->TypeSize), 
                    (v->Size - pos - 1) * v->TypeSize);
        --v->Size;
        if (v->Capacity / VECTOR_CAPACITY_MIN_USED < v->Size) 
            VectorReserve(v, v->Size * VECTOR_CAPACITY_INCREMENT);
    }
}

#endif // SYSTEM_DATATYPES_VECTOR_H
