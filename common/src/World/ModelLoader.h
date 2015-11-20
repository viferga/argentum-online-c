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

#ifndef WORLD_MODEL_LOADER_H
#define WORLD_MODEL_LOADER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <DataType/Vector.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Forward declarations
////////////////////////////////////////////////////////////
struct ModelResourceType;

struct ModelLoadCallbackType;

struct ModelLoadBuildType;

////////////////////////////////////////////////////////////
// Type definitions
////////////////////////////////////////////////////////////
typedef struct ModelResourceType * ModelResourceType;				//< Opaque model resource handler type definition

typedef struct ModelLoadCallbackType * ModelLoadCallbackType;		//< On load callback block type (promise)

typedef bool (*ModelLoadCallbackFunc)(ModelLoadCallbackType);		//< On load callback function type (callback)

typedef struct ModelLoadBuildType * ModelLoadBuildType;				//< Builder pattern for register callbacks

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
typedef struct ModelResourceCallbackType
{
	Vector (*Triangles)(ModelResourceType);							//< Retreive a vector of Vector3ui
	Vector (*Position)(ModelResourceType);							//< Retreive a vector of Vector3f
	Vector (*Normal)(ModelResourceType);							//< Retreive a vector of Vector3f
	Vector (*Tangent)(ModelResourceType);							//< Retreive a vector of Vector4f
	Vector (*TextureCoord)(ModelResourceType);						//< Retreive a vector of Vector2f
	Vector (*BlendIndex)(ModelResourceType);						//< Retreive a vector of Vector4ub
	Vector (*BlendWeight)(ModelResourceType);						//< Retreive a vector of Vector4ub

	// ..

} * ModelResourceCallbackType;

struct ModelLoadCallbackType
{
	// ..
	char * Name;													//< Resource name
	ModelResourceType Resource;										//< Resource opaque handle
	ModelResourceCallbackType ResourceTable;						//< Resource vtable for retreive data
	ModelLoadCallbackFunc Func;										//< Callback pointer to itself
};

struct ModelLoadBuildType
{
	ModelLoadBuildType (*Build)(ModelLoadCallbackFunc);				//< Build callback
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Register on load callback
////////////////////////////////////////////////////////////
ModelLoadBuildType ModelLoadRegisterCallback(ModelLoadCallbackFunc Callback);

////////////////////////////////////////////////////////////
/// Unregister on load callback
////////////////////////////////////////////////////////////
void ModelLoadUnregisterCallback(ModelLoadCallbackFunc Callback);

////////////////////////////////////////////////////////////
/// Load model from file
////////////////////////////////////////////////////////////
bool ModelLoadFromFile(char * FileName);

#endif // WORLD_MODEL_LOADER_H
