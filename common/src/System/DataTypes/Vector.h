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
#include <string.h> // memcpy, memmove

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
	uinteger	tsize;
	uinteger	capacity;
    uinteger	size;
    void *		data;
};

typedef struct VectorType * Vector;


////////////////////////////////////////////////////////////
// Function prototypes
////////////////////////////////////////////////////////////

static inline Vector VectorNew(uinteger type_size);
static inline Vector VectorNewReserve(uinteger size, uinteger type_size);
static inline void VectorDestroy(Vector v);
static inline void VectorReserve(Vector v, uinteger capacity);
static inline void VectorResize(Vector v, uinteger size);
static inline void VectorClear(Vector v);
//macro: Vector VectorNewT(typename type);
//macro: Vector VectorNewReserveT(size, typename type);

static inline uinteger VectorCapacity(Vector v);
static inline uinteger VectorSize(Vector v);
static inline uinteger VectorEmpty(Vector v);

static inline void* VectorFront(Vector v);
static inline void* VectorBack(Vector v);
static inline void* VectorAt(Vector v, uinteger pos);
static inline void VectorSet(Vector v, uinteger pos, void *element);
//macro: Type& VectorFrontT(Vector v, typename Type);
//macro: Type& VectorBackT(Vector v, typename Type);
//macro: Type& VectorAtT(Vector v, uinteger pos, typename type);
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

#define VectorTypeFatalError(err) do{fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, err); \
                                     exit(EXIT_FAILURE);}while(0)

#define VectorTypeDataPosbytes(v, bytes) ((void*) (((char*)v->data) + (bytes)))


////////////////////////////////////////////////////////////
// Public macros
////////////////////////////////////////////////////////////

// Creates a new vector to content elements of type 'type'
#define VectorNewT(type) \
    VectorNew(sizeof(type))
// Creates a new vector of size 'size' to content elemenents of type 'type'
#define VectorNewReserveT(size, type) \
    VectorNewReserve(size, sizeof(type))

// Returns a reference to a object of type 'type'
//   (Change this objects will change the objects in the vector)
#define VectorFrontT(v, type) \
    (*((type*) VectorFront(v)))
#define VectorBackT(v, type) \
    (*((type*) VectorBack(v)))
#define VectorAtT(v, pos, type) \
    (*((type*) VectorAt(v, pos)))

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

#define VectorSetC(v, pos, constant, type) \
    do{ type cnst = constant; \
        VectorSet(v, pos, &cnst); }while(0)
#define VectorPushBackC(v, constant, type) \
    do{ type cnst = constant; \
        VectorPushBack(v, &cnst); }while(0)
#define VectorPushFrontC(v, constant, type) \
    do{ type cnst = constant; \
        VectorPushFront(v, &cnst); }while(0)
#define VectorInsertC(v, pos, constant, type) \
    do{ type cnst = constant; \
        VectorInsert(v, pos, &cnst); }while(0)

////////////////////////////////////////////////////////////
// Public functions
////////////////////////////////////////////////////////////

// Creates a vector whose elements have size 'type_size'
static inline Vector VectorNew(uinteger type_size) 
{
    Vector v = (Vector)Allocate(sizeof(struct VectorType));

    if(v == NULL) 
    {
		return NULL;
    }

    v->tsize = type_size;
    v->capacity = VECTOR_CAPACITY_MIN;
    v->size = 0;
    v->data = Allocate(v->capacity * v->tsize);

    if(v->data == NULL) 
    {
		return NULL;
    }

    return v;
}

// Creates a vector with 'size' elements that have size 'type_size'
static inline Vector VectorNewReserve(uinteger size, uinteger type_size) 
{
    Vector v = (Vector) Allocate(sizeof(struct VectorType));

    if(v == NULL) 
    {
		return NULL;
    }

    v->tsize = type_size;
    v->capacity = (size < VECTOR_CAPACITY_MIN) ? VECTOR_CAPACITY_MIN : size;
    v->size = size;
    v->data = Allocate(v->capacity * v->tsize);

    if(v->data == NULL) 
    {
		return NULL;
    }

    return v;
}

// Free all the memory
//   After that te object is unusable
//   Ddon't apply the function twice over the same object
static inline void VectorDestroy(Vector v) 
{
    Deallocate(v->data);
    Deallocate(v);
}

// Request a change in the capacity
static inline void VectorReserve(Vector v, uinteger capacity) 
{
    if(capacity < v->size) 
        v->size = capacity;
    if(capacity < VECTOR_CAPACITY_MIN) 
        capacity = VECTOR_CAPACITY_MIN;
    if(capacity != v->capacity) 
    {
        register void *newdata = realloc(v->data, capacity * v->tsize);
        if(newdata == NULL) 
        {
//            fprintf(stderr, "vector: Allocate error: %s\n",strerror(errno));
//            exit(EXIT_FAILURE);
        }
        v->data = newdata;
    }
    v->capacity = capacity;
}

// Resizes the container so that it contains 'size' elements
static inline void VectorResize(Vector v, uinteger size) 
{
    if(v->capacity < size) 
        VectorReserve(v, size);
    v->size = size;
    if(v->size < v->capacity/VECTOR_CAPACITY_MIN_USED)
        VectorReserve(v, v->size * VECTOR_CAPACITY_INCREMENT);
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
    return v->capacity;
}

// Returns the amount of object in the v
static inline uinteger VectorSize(Vector v) 
{
    return v->size;
}

// Returns true if the vector if empty (size is 0)
static inline uinteger VectorEmpty(Vector v) 
{
    return v->size == 0;
}

// Returns a pointer to the first object
static inline void* VectorFront(Vector v) 
{
    return v->data;
}

// Returns a pointer to the last object
static inline void* VectorBack(Vector v) 
{
    return VectorTypeDataPosbytes(v, (v->size - 1) * v->tsize);
}

// Return a pointer to the object in the position 'pos'
//   [ 0 <= pos <= VectorSize(v)-1 ]
static inline void* VectorAt(Vector v, uinteger pos) {
    return VectorTypeDataPosbytes(v, pos * v->tsize);
}

// Sets the object in the position 'pos' to the same of the object pointed by 'element'
static inline void VectorSet(Vector v, uinteger pos, void *element) 
{
    memcpy(VectorTypeDataPosbytes(v, pos * v->tsize), element, v->tsize);
}

// Adds an object to the end of the vector whithout initializing them
//   (Increments the allocated memory if necesary)
//   (The new element could contain garbage)
static inline void VectorPushBackEmpty(Vector v) 
{
    if(v->size == v->capacity) 
        VectorReserve(v, v->capacity * VECTOR_CAPACITY_INCREMENT);
    ++v->size;
}

// Adds an object to the end of the vector
//   (Increments the allocated memory if necesary)
static inline void VectorPushBack(Vector v, void *element) 
{
    if(v->size == v->capacity) 
        VectorReserve(v, v->capacity * VECTOR_CAPACITY_INCREMENT);
    memcpy(VectorTypeDataPosbytes(v, v->size * v->tsize), element, v->tsize);
    ++v->size;
}

// Deletes the last object of the vector
//   (Decrements the allocated memory if necesary)
static inline void VectorPopBack(Vector v) 
{
    if(v->size > 0)
    {
        --v->size;
        if(v->capacity / VECTOR_CAPACITY_MIN_USED < v->size) 
            VectorReserve(v, v->size * VECTOR_CAPACITY_INCREMENT);
    }
}

// Adds an object in the first position whithout initializing them
//   (Increments the allocated memory if necesary)
//   (The new element could contain garbage)
static inline void VectorPushFrontEmpty(Vector v) 
{
    if(v->size == v->capacity) 
        VectorReserve(v, v->capacity * VECTOR_CAPACITY_INCREMENT);
    memmove(VectorTypeDataPosbytes(v, v->tsize), v->data, v->size * v->tsize);
    ++v->size;
}

// Adds an object in the first position
//   (Increments the allocated memory if necesary)
static inline void VectorPushFront(Vector v, void *element) 
{
    if(v->size == v->capacity) 
        VectorReserve(v, v->capacity * VECTOR_CAPACITY_INCREMENT);
    memmove(VectorTypeDataPosbytes(v, v->tsize), v->data, v->size * v->tsize);
    memcpy(v->data, element, v->tsize);
    ++v->size;
}

// Deletes the first object
//   (Decrements the allocated memory if necesary)
static inline void VectorPopFront(Vector v) 
{
    if(v->size > 0)
    {
        --v->size;
        memmove(v->data, VectorTypeDataPosbytes(v, v->tsize), v->size * v->tsize);
        if(v->capacity / VECTOR_CAPACITY_MIN_USED < v->size) 
            VectorReserve(v, v->size * VECTOR_CAPACITY_INCREMENT);
    }
}

// Adds an object in the position 'pos' whithout initializing them
//   [ 0 <= pos <= VectorSize(v)-1 ]
//   The objects in position 'pos' and upper will be moved
//   (Increments the allocated memory if necesary)
//   (The new element could contain garbage)
static inline void VectorInsertEmpty(Vector v, uinteger pos) 
{
    if(v->size == v->capacity) 
        VectorReserve(v, v->capacity * VECTOR_CAPACITY_INCREMENT);
    if(pos < v->size)
    {
        memmove(VectorTypeDataPosbytes(v, pos * v->tsize), 
                VectorTypeDataPosbytes(v, (pos+1) * v->tsize), 
                (v->size - pos) * v->tsize);
    }
    ++v->size;
}

// Adds an object in the position 'pos'
//   [ 0 <= pos <= VectorSize(v)-1 ]
//   The objects in position 'pos' and upper will be moved
//   (Increments the allocated memory if necesary)
static inline void VectorInsert(Vector v, uinteger pos, void *element) 
{
    if(v->size == v->capacity) 
        VectorReserve(v, v->capacity * VECTOR_CAPACITY_INCREMENT);
    if(pos >= v->size)
    {
        memcpy(VectorTypeDataPosbytes(v, v->size * v->tsize), element, v->tsize);
    }
    else
    {
        memmove(VectorTypeDataPosbytes(v, pos * v->tsize), 
                VectorTypeDataPosbytes(v, (pos+1) * v->tsize), 
                (v->size - pos) * v->tsize);
        memcpy(VectorTypeDataPosbytes(v, pos * v->tsize), element, v->tsize);
    }
    ++v->size;
}

// Deletes an object in the position pos
//   (Decrements the allocated memory if necesary)
static inline void VectorErase(Vector v, uinteger pos) 
{
    if(pos < v->size)
    {
        if(pos < v->size - 1)
            memmove(VectorTypeDataPosbytes(v, pos * v->tsize), 
                    VectorTypeDataPosbytes(v, (pos+1) * v->tsize), 
                    (v->size - pos - 1) * v->tsize);
        --v->size;
        if(v->capacity / VECTOR_CAPACITY_MIN_USED < v->size) 
            VectorReserve(v, v->size * VECTOR_CAPACITY_INCREMENT);
    }
}

#endif // SYSTEM_DATATYPES_VECTOR_H
