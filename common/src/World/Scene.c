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
#include <World/Scene.h>
#include <World/Camera.h>
#include <World/Terrain.h>
#include <World/Model.h>

#include <Window/Window.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define SCENE_QUALITY_HIGH                  0x00
#define SCENE_QUALITY_MEDIUM                0x01
#define SCENE_QUALITY_LOW                   0x02
#define SCENE_DEFAULT_QUALITY               SCENE_QUALITY_LOW

// todo: check why entity system breaks when using more than 256 entities
//		 the problem appears making the entity number 256 as null
#define SCENE_DEFAULT_ENTITIES_SIZE			0x0 // 0x02FF

#if (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_LOW)
#   define SCENE_DEFAULT_SIZE				512.0f
#elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_MEDIUM)
#   define SCENE_DEFAULT_SIZE				1024.0f
#elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_HIGH)
#   define SCENE_DEFAULT_SIZE				2048.0f
#endif

#define SCENE_DEFAULT_SIZE_HALF				SCENE_DEFAULT_SIZE / 2.0f

#define SCENE_DEFAULT_CAMERA_TYPE_BASE		0x00
#define SCENE_DEFAULT_CAMERA_TYPE_SPRING	0x01
#define SCENE_DEFAULT_CAMERA_TYPE			SCENE_DEFAULT_CAMERA_TYPE_SPRING

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Returns the scene min bound
////////////////////////////////////////////////////////////
struct Vector3f * SceneMinBound()
{
    static struct Vector3f MinBound = { -SCENE_DEFAULT_SIZE_HALF, -SCENE_DEFAULT_SIZE_HALF, -SCENE_DEFAULT_SIZE_HALF };

    return &MinBound;
}

////////////////////////////////////////////////////////////
/// Returns the scene max bound
////////////////////////////////////////////////////////////
struct Vector3f * SceneMaxBound()
{
    static struct Vector3f MaxBound = { SCENE_DEFAULT_SIZE_HALF, SCENE_DEFAULT_SIZE_HALF, SCENE_DEFAULT_SIZE_HALF };

    return &MaxBound;
}

////////////////////////////////////////////////////////////
/// Returns the scene scale
////////////////////////////////////////////////////////////
struct Vector3f * SceneScale()
{
    #if (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_LOW)
    static struct Vector3f Scale = { 100.0f, 100.0f, 10.0f };
    #elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_MEDIUM)
    static struct Vector3f Scale = { 50.0f, 50.0f, 5.0f };
    #elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_HIGH)
    static struct Vector3f Scale = { 25.0f, 25.0f, 2.5f };
    #endif

    return &Scale;
}

////////////////////////////////////////////////////////////
/// Create an entity and insert it into the scene
////////////////////////////////////////////////////////////
EntityIdType SceneEntityCreate(struct SceneType * Scene, uinteger Type, bool Insert)
{
	if (Scene)
	{
		// Initialize entity
		EntityIdType EntityId = EntityCreate(Type);

		if (EntityId != ENTITY_INDEX_INVALID)
		{
			struct EntityIdPairType EntityIdPair;

			// Insert pair to identify the entity easily in octree
			EntityIdPair.Type = Type;
			EntityIdPair.Id = EntityId;

            if (Insert)
            {
                // Add entity to the octree
                OctreeAddEntity(Scene->Octree, &EntityIdPair);
            }

			return EntityId;
		}
	}

	return ENTITY_INDEX_INVALID;
}

////////////////////////////////////////////////////////////
/// Create a camera for the scene
////////////////////////////////////////////////////////////
void SceneCameraCreate(struct SceneType * Scene)
{
	if (Scene)
	{
		// Create camera entity
		EntityIdType EntityId = SceneEntityCreate(Scene, ENTITY_TYPE_CAMERA, false);

		// Initialize camera entity
		if (EntityId != ENTITY_INDEX_INVALID)
		{
			struct Vector3f Target = { 0.0f, 0.0f, 0.0f }; // todo: change by target position
			struct Vector3f Eye = { 0.0f, 2000.0f, 2000.0f }; // todo: change target Z by the height when target is updated
			struct Vector3f Up = { 0.0f, 0.0f, 1.0f };

			struct EntityType * Entity = EntityGet(ENTITY_TYPE_CAMERA, EntityId);

			// Obtain base component data reference
			struct ComponentType * Base = EntityComponentBase(Entity);
			struct CameraComponentBaseType * BaseType = ComponentTypeDerived(Base, struct CameraComponentBaseType);

			// Obtain transform component data reference
			struct ComponentType * Transform = EntityComponentTransform(Entity);
			struct CameraComponentTransformType * TransformType = ComponentTypeDerived(Transform, struct CameraComponentTransformType);

			// Initialize camera
			#if (SCENE_DEFAULT_CAMERA_TYPE == SCENE_DEFAULT_CAMERA_TYPE_BASE)
				BaseType->Initialize(Entity, "Scene Main Camera");
			#elif (SCENE_DEFAULT_CAMERA_TYPE == SCENE_DEFAULT_CAMERA_TYPE_SPRING)
				BaseType->InitializeSpring(Entity, "Scene Main Camera", CAMERA_BASE_SPRING_DEFAULT);
			#endif

			// Reset camera projection
			BaseType->Perspective(Entity, CAMERA_BASE_FOVX_DEFAULT, (float)(WindowWidth) / (float)(WindowHeight), CAMERA_BASE_ZNEAR_DEFAULT, CAMERA_BASE_ZFAR_DEFAULT);

			// Reset camera view
			BaseType->LookAt(Entity, &Eye, &Target, &Up);

			// First update
			TransformType->Update(Entity, 1.0f);
		}

		// Set current camera of the scene
		Scene->CameraId = EntityId;
	}
}

////////////////////////////////////////////////////////////
/// Create a terrain for the scene
////////////////////////////////////////////////////////////
void SceneTerrainCreate(struct SceneType * Scene)
{
	if (Scene)
	{
		// Create terrain entity
		EntityIdType EntityId = SceneEntityCreate(Scene, ENTITY_TYPE_TERRAIN, true);

		// Initialize terrain entity
		if (EntityId != ENTITY_INDEX_INVALID)
		{
			// Default base properties
			uinteger Index = 1;
			#if (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_LOW)
			uinteger HeightMapSize = 512;
			uinteger HeightMapTile = 2;
			#elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_MEDIUM)
			uinteger HeightMapSize = 1024;
			uinteger HeightMapTile = 1;
			#elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_HIGH)
			uinteger HeightMapSize = 2048;
			uinteger HeightMapTile = 1;
			#endif
			uinteger PatchSize = 16;

			// Default render properties
			#if (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_LOW)
			uinteger TextureSize = 512;
			uinteger TextureTile = 1;
			#elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_MEDIUM)
			uinteger TextureSize = 1024;
			uinteger TextureTile = 1;
			#elif (SCENE_DEFAULT_QUALITY == SCENE_QUALITY_HIGH)
			uinteger TextureSize = 2048;
			uinteger TextureTile = 1;
			#endif
			uinteger BaseTextureTile = 64;
			uinteger PatchVertexCacheSize = 4 * 1024;
			uinteger PatchIndexCacheSize = 1024;

			struct EntityType * Entity = EntityGet(ENTITY_TYPE_TERRAIN, EntityId);

			// Obtain transform component data reference
			struct ComponentType * Transform = EntityComponentTransform(Entity);
			struct ComponentTransformType * TransformType = ComponentTypeTransform(Transform);

			// Obtain base component data reference
			struct ComponentType * Base = EntityComponentBase(Entity);
			struct TerrainComponentBaseType * BaseType = ComponentTypeDerived(Base, struct TerrainComponentBaseType);

			// Obtain render component data reference
			struct ComponentType * Render = EntityComponentRender(Entity);
			struct TerrainComponentRenderType * RenderType = ComponentTypeRenderDerived(Render, struct TerrainComponentRenderType);

			// Initialize terrain transform
			TransformType->Scale(Entity, SceneScale());

			TransformType->Move(Entity, SceneMinBound());

			// Initialize terrain base
			BaseType->Initialize(Entity, Index, HeightMapSize, HeightMapTile, PatchSize, SceneScale());

			// Initialize terrain render camera target
			RenderType->SetCameraTarget(Entity, Scene->CameraId);

			// Initialize terrain
			RenderType->Initialize(Entity, WindowHeight, TextureSize, TextureTile, BaseTextureTile, PatchVertexCacheSize, PatchIndexCacheSize);
		}
	}
}

////////////////////////////////////////////////////////////
/// Create a player for the scene
////////////////////////////////////////////////////////////
void ScenePlayerCreate(struct SceneType * Scene)
{
	if (Scene)
	{
		// Create terrain entity
		EntityIdType EntityId = SceneEntityCreate(Scene, ENTITY_TYPE_MODEL, true);

		// Initialize terrain entity
		if (EntityId != ENTITY_INDEX_INVALID)
		{
		    // ..


			// TEST: Remove
			ModelLoadFromFile("data/models/test/Test.iqm");

		}
	}
}
////////////////////////////////////////////////////////////
/// Get the camera of the scene
////////////////////////////////////////////////////////////
struct EntityType * SceneCameraGet(struct SceneType * Scene)
{
	if (Scene && Scene->CameraId != ENTITY_INDEX_INVALID)
	{
		return EntityGet(ENTITY_TYPE_CAMERA, Scene->CameraId);
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Create a scene by default
////////////////////////////////////////////////////////////
bool SceneCreateDefault(struct SceneType * Scene)
{
	if (Scene)
	{
		uinteger i;

		// Create camera entity
		SceneCameraCreate(Scene);

		// Copy entities to the scene
		for (i = 0; i < SCENE_DEFAULT_ENTITIES_SIZE; ++i)
		{
			EntityIdType EntityId = SceneEntityCreate(Scene, ENTITY_TYPE_POINT, true);

            if (EntityId != ENTITY_INDEX_INVALID)
			{
			    struct EntityType * Entity = EntityGet(ENTITY_TYPE_POINT, EntityId);

                // Obtain base component data reference
                struct ComponentType * Transform = EntityComponentTransform(Entity);
                struct ComponentTransformType * TransformType = ComponentTypeTransform(Transform);

                // Randomize position
                #define FloatRandom(Range, Half)	((((float)rand() / (float)(RAND_MAX)) * Range) - Half)

                struct Vector3f Position =
                {
                    FloatRandom(SCENE_DEFAULT_SIZE, SCENE_DEFAULT_SIZE_HALF),
                    FloatRandom(SCENE_DEFAULT_SIZE, SCENE_DEFAULT_SIZE_HALF),
                    FloatRandom(SCENE_DEFAULT_SIZE, SCENE_DEFAULT_SIZE_HALF)
                };

                #undef FloatRandom

                // Set position
                TransformType->Move(Entity, &Position);

                // Scale
                TransformType->Scale(Entity, SceneScale());
			}
		}

		// Create the player
		ScenePlayerCreate(Scene);

		// Create the terrain
		SceneTerrainCreate(Scene);

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Load a scene from given index
////////////////////////////////////////////////////////////
bool SceneLoad(struct SceneType * Scene, uinteger Index)
{
	if (Scene)
	{
		struct BoundingBox OctreeBounds;
		struct Vector3f OctreeMinBound, OctreeMaxBound;

		// Copy index
		Scene->Index = Index;

		// Create octree
		Scene->Octree = OctreeCreate();

		// Initialize octree bounds
		Vector3fMultiplyVectorEx(&OctreeMinBound, SceneMinBound(), SceneScale());

		Vector3fMultiplyVectorEx(&OctreeMaxBound, SceneMaxBound(), SceneScale());

		BoundingBoxSet(&OctreeBounds, &OctreeMinBound, &OctreeMaxBound);

        // Initialize octree
		if (OctreeInitialize(Scene->Octree, NULL, &OctreeBounds, 0, OCTREE_NODE_TYPE_ROOT))
		{
			// Initialize entity manager
			Scene->EntityManager = EntityManagerCreate();

			// Create a default scene
			return SceneCreateDefault(Scene);
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Add an entity to the scene (octree)
////////////////////////////////////////////////////////////
void SceneInsertEntity(struct SceneType * Scene, struct EntityType * Entity)
{
	if (Scene && Entity)
	{
		struct EntityIdPairType EntityIdPair;

		// Insert pair to identify the entity easily in octree
		EntityIdPair.Type = Entity->Factory->Type;
		EntityIdPair.Id = Entity->Index;

		OctreeAddEntity(Scene->Octree, &EntityIdPair);
	}
}

////////////////////////////////////////////////////////////
/// Remove an entity from scene (octree)
////////////////////////////////////////////////////////////
void SceneRemoveEntity(struct SceneType * Scene, struct EntityType * Entity)
{
	if (Scene && Entity)
	{
		struct EntityIdPairType EntityIdPair;

		// Insert pair to identify the entity easily in octree
		EntityIdPair.Type = Entity->Factory->Type;
		EntityIdPair.Id = Entity->Index;

		OctreeRemoveEntity(Scene->Octree, &EntityIdPair);
	}
}

////////////////////////////////////////////////////////////
/// Destroy a scene
////////////////////////////////////////////////////////////
void SceneDestroy(struct SceneType * Scene)
{
	if (Scene)
	{
		// Destroy entity manager
		EntityManagerDestroy(Scene->EntityManager);

		// Destroy the octree
		OctreeDestroy(Scene->Octree);
	}
}
