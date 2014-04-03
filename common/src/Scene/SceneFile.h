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

#ifndef SCENE_SCENE_FILE_H
#define SCENE_SCENE_FILE_H

/////////////////////////////////////////////////////////////////////////////////
// Scene System Documentation
//
//	- Scene Data Structure 
//
//		SceneDescriptor :
//		 A table that describes the position of scenes in the world
//
//		SceneHeader :
//		 Version must be always 4 byes length to allow backward compatibility
//
//		SceneHeaderEntity :
//		 A scene only has one terrain, because the subdivision in patches is done
//		 during loading time internally by itself, depending on its specifications
//
//		 Each entity counters are refered to game dependant ones
//		 That entities associated to Player, are hold by octree but not stored in
//		 the scene
//
//		 For example, a particle or light can be attached to a player, these ones
//		 will be not stored here or players by itself
//
//		 Also this will be only related to scene, all information about
//		 description or properties or behaviour will be in database or gamelogic
//
//		EntityChunck :
//		 Defines the basic properties of an entity, it doesn't have an specified
//		 table, each entity inherits it.
//
//
//
//
// - Scene File Structure
//		Common :
//		 [Scene Header]
//		 [Scene Entity Chunk]
//		 [Scene Terrain Chunk Table] -> [Scene Entity Chunk] (1:1)
//		 [Scene Model Chunk Table] -> [Scene Entity Chunk] (1:1)
//		 [Scene Model Collision Table] -> [Scene Model Chunk Table] (1:n)
//		 [Scene Light Chunk Table] -> [Scene Entity Chunk] (1:1)
//		 [Scene Light Collision Chunk Table] -> [Scene Light Chunk Table] (1:1)
//
//		Client :
//		 [Scene Terrain Roam Chunk Table] -> [Scene Terrain Chunk Table] (n:1)
//		 [Scene Model Render Table] -> [Scene Model Chunk Table] (1:1)
//		 [Scene Light Render Chunk Table] -> [Scene Light Chunk Table] (1:1)
//
//		Server :
//		 [Scene Descriptor]
//		 [Scene Trigger Chunk Table] -> [Scene Entity Chunk] (1:1)
//
//
//
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <Math/Geometry/Vector.h>
#include <Math/Geometry/Quaternion.h>

////////////////////////////////////////////////////////////
// Scene file definitions
////////////////////////////////////////////////////////////
#define SCENE_TABLE_TYPE_TERRAIN		0x01 << 0x00
#define SCENE_TABLE_TYPE_TRIGGER		0x01 << 0x01
#define SCENE_TABLE_TYPE_MODEL			0x01 << 0x02
#define SCENE_TABLE_TYPE_LIGHT			0x01 << 0x03

#define SCENE_HEADER_TITLE_LENGTH		0x40
#define SCENE_HEADER_DESC_LENGTH		0xFF

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct SceneDescriptorType
{
	uint32		Width;								///< Number of scenes (x-axis)
	uint32		Height;								///< Number of scenes (y-axis)
	uint32 *	Buffer;								///< World map table
};

struct SceneHeaderType
{
	uint32		Version;							///< Scene version
	char		Title[SCENE_HEADER_TITLE_LENGTH];	///< Scene title
	char		Desc[SCENE_HEADER_DESC_LENGTH];		///< Scene description
};

struct SceneTerrainRoamChunk
{
	uint32				FrameVariance;				///< Terrain frame variance for calculating roam
	uint32				DesiredTriangles;			///< Desired triangles per patch
	uint32				PoolSize;					///< Size of triangle pool
	float				WaterHeight;				///< Height of the water in the terrain (0.0f == disabled)
	uint32				LayerCount;					///< Number of terrain layers

	uint32				TextureCount;				///< Total number of textures associated to terrain
	uint32 *			TextureList;				///< Texture list associated to terrain
	uint32 *			PatchTextureListSizes;		///< Size of texture list of each patch
	uint32 **			PatchTextureList;			///< All texture lists for all patches

	float *				TextureCoordinates;			///< List of texture coordinates for all patches
	float *				ColorCoordinates;			///< List of color coordinates for all patches
};

struct SceneTerrainCollisionChunk
{
	// todo
	uint32 todo;
};

struct SceneTerrainChunk
{
	// Generic
	uint32				Size;						///< Terrain size (must be power of two)
	uint32				PatchCount;					///< Number of patches (must be power of two)
	uint8 *				Heightmap;					///< Buffer containing the heightmap

	union
	{
		struct
		{
			struct SceneTerrainCollisionChunk	Collision;
		} Control;

		struct
		{
			struct SceneTerrainCollisionChunk	Collision;
			struct SceneTerrainRoamChunk		Roam;
		} Render;

	} Attributes;
};

struct SceneTriggerCollisionChunk
{
	float Radius;
};

struct SceneTriggerRenderChunk
{
	// todo
	uint32 todo;
};

struct SceneTriggerChunk
{
	uint32				Type;						///< Type of trigger

	union
	{
		struct
		{
			struct SceneTriggerCollisionChunk	Collision;
		} Control;

		struct
		{
			struct SceneTriggerCollisionChunk	Collision;
			struct SceneTriggerRenderChunk *	Render;
		} Render;
	};
};

struct SceneModelCollisionChunk
{
	struct BoundingBox *	BoxList;
	uint32					Count;
};

struct SceneModelPhysicsChunk
{
	struct ModelJoint *		JointList;
	uint32					Count;
};

struct SceneModelRenderChunk
{
	// todo
	uint32 todo;
};

struct SceneModelChunk
{
	// Reference to mesh table
	uint32				Mesh;						///< Mesh index

	// Reference to animation table
	struct
	{
		uint32				Cursor;					///< Current frame of the animation
		uint32				Current;				///< Current animation id
		uint32				Count;					///< Number of animations	
		uint32 *			List;					///< Animations list
	} Animation;

	// Not stored in same file
	union
	{
		struct
		{
			struct SceneModelCollisionChunk *	Collision;
			struct SceneModelPhysicsChunk *		Physics;
		} Control;

		struct
		{
			struct SceneModelCollisionChunk *	Collision;
			struct SceneModelPhysicsChunk *		Physics;
			struct SceneModelRenderChunk *		Render;
		} Render;
	};
};

struct SceneLightCollisionChunk
{
	float Radius;
};

struct SceneLightRenderChunk
{
	uint32	Type;			// Spot, Point
	float	Ambient[4];
	float	Diffuse[4];
	float	Specular[4];
	float	Attenuation[3];	// 0 : Constant, 1 : Linear, 2 : Quadratic
};

struct SceneLightChunk
{
	// Mixed references
	union
	{
		struct
		{
			struct SceneLightCollisionChunk		Collision;
		} Control;

		struct
		{
			struct SceneLightCollisionChunk		Collision;
			struct SceneLightRenderChunk *		Render;
		} Render;
	};
};

struct SceneEntityChunckType
{
	struct Vector3f		Position;
	struct Vector3f		Scale;
	struct Vector3f		Force;
	struct Vector3f		Rotation;
	struct Quaternion	Orientation;
	float				Mass;

	union
	{
		struct SceneTerrainChunk		Terrain;
		struct SceneTriggerChunk		Trigger;
		struct SceneModelChunk			Model;
		struct SceneLightChunk			Light;
	} Chunk;
};

// Generic tables

struct SceneEntityChunkList
{
	struct SceneEntityChunckType *		EntityList;
};

struct SceneEntityChunkTableInfo
{
	uint32 *							Count;
};

struct SceneEntityChunkTable
{
	uint32								Types;
	struct SceneEntityChunkList *		Table;
};

// Independent tables

struct SceneTriggerRenderTable
{
	uint32								Count;
	struct SceneTriggerRenderChunk *	TriggerRenderList;
};

struct SceneModelCollisionTable
{
	uint32								Count;
	struct SceneModelCollisionChunk *	ModelCollisionList;
};

struct SceneModelPhysicsTable
{
	uint32								Count;
	struct SceneModelPhysicsChunk *		ModelPhysicsList;
};

struct SceneModelRenderTable
{
	uint32								Count;
	struct SceneModelRenderChunk *		ModelRenderList;
};

struct SceneLightRenderTable
{
	uint32								Count;
	struct SceneLightRenderChunk *		LightRenderList;
};

// Main data structures

struct SceneChunk
{
	struct SceneHeaderType				Header;
	struct SceneEntityChunkTableInfo	Info;
	struct SceneEntityChunkTable		EntityChunk;
};

struct SceneDescriptorChunk
{
	struct SceneDescriptorType			Info;
	struct SceneChunk *					Table;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

bool SceneLoadDescriptor(struct SceneDescriptorChunk * Descriptor, uint8 * Buffer, uint32 Size);

bool SceneStoreDescriptor(struct SceneDescriptorChunk * Descriptor, uint8 * Buffer, uint32 * Size);

bool SceneLoadChunk(struct SceneChunk * Chunk, uint8 * Buffer, uint32 Size);

bool SceneStoreChunk(struct SceneChunk * Chunk, uint8 * Buffer, uint32 * Size);

bool SceneLoadChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size);

bool SceneStoreChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size);

// Generic tables loading

bool SceneLoadTerrainChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size);

bool SceneLoadTriggerChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size);

bool SceneLoadModelChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size);

bool SceneLoadLightChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size);

// Generic tables storing

bool SceneStoreTerrainChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size);

bool SceneStoreTriggerChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size);

bool SceneStoreModelChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size);

bool SceneStoreLightChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size);

// Independent tables loading

bool SceneLoadTriggerRenderTable(struct SceneTriggerRenderTable * Table, uint8 * Buffer, uint32 Size);

bool SceneLoadModelCollisionTable(struct SceneModelCollisionTable * Table, uint8 * Buffer, uint32 Size);

bool SceneLoadModelPhysicsTable(struct SceneModelPhysicsTable * Table, uint8 * Buffer, uint32 Size);

bool SceneLoadModelRenderTable(struct SceneModelRenderTable * Table, uint8 * Buffer, uint32 Size);

bool SceneLoadLightRenderTable(struct SceneLightRenderTable * Table, uint8 * Buffer, uint32 Size);

// Independent tables storing

bool SceneStoreTriggerRenderTable(struct SceneTriggerRenderTable * Table, uint8 * Buffer, uint32 * Size);

bool SceneStoreModelCollisionTable(struct SceneModelCollisionTable * Table, uint8 * Buffer, uint32 * Size);

bool SceneStoreModelPhysicsTable(struct SceneModelPhysicsTable * Table, uint8 * Buffer, uint32 * Size);

bool SceneStoreModelRenderTable(struct SceneModelRenderTable * Table, uint8 * Buffer, uint32 * Size);

bool SceneStoreLightRenderTable(struct SceneLightRenderTable * Table, uint8 * Buffer, uint32 * Size);

#endif // SCENE_SCENE_FILE_H
