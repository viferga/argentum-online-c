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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <World/Scene.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define SCENE_DEFAULT_ENTITIES_SIZE		0x0200
#define SCENE_DEFAULT_SIZE				1024.0f
#define SCENE_DEFAULT_SIZE_HALF			SCENE_DEFAULT_SIZE / 2.0f

cassert((OCTREE_MAX_ENTITY_SIZE >= (SCENE_DEFAULT_ENTITIES_SIZE / 2)));

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Load a scene from given index
////////////////////////////////////////////////////////////
bool SceneLoad(struct SceneType * Scene, uint32 Index)
{
	struct BoundingBox OctreeBounds;
	struct Vector3f OctreeMinBound, OctreeMaxBound;

	// Copy index
	Scene->Index = Index;

	// Initialize octree
	Scene->Octree = OctreeCreate();

	// Initialize octree bounds
	Vector3fSet(&OctreeMinBound, -SCENE_DEFAULT_SIZE_HALF, -SCENE_DEFAULT_SIZE_HALF, -SCENE_DEFAULT_SIZE_HALF);
	Vector3fSet(&OctreeMaxBound, SCENE_DEFAULT_SIZE_HALF, SCENE_DEFAULT_SIZE_HALF, SCENE_DEFAULT_SIZE_HALF);

	BoundingBoxSet(&OctreeBounds, &OctreeMinBound, &OctreeMaxBound);

	if (OctreeInitialize(Scene->Octree, NULL, &OctreeBounds, 0, OCTREE_NODE_TYPE_ROOT))
	{
		uinteger i;

		// Initialize entity manager
		Scene->EntityManager = EntityManagerCreate();

		// Copy entities to the scene
		for (i = 0; i < SCENE_DEFAULT_ENTITIES_SIZE; ++i)
		{
			EntityIdType EntityId = EntityCreate(ENTITY_TYPE_POINT);

			// uint32 Id = EntityManagerInsert(Scene->EntityManager, Entity);

			if (EntityId != ENTITY_INDEX_INVALID)
			{
				struct EntityIdPairType EntityIdPair;

				// Insert pair to identify the entity easily in octree
				EntityIdPair.Type = ENTITY_TYPE_POINT;
				EntityIdPair.Id = EntityId;

				// Add entity to the octree
				OctreeAddEntity(Scene->Octree, &EntityIdPair);
			}
			else
			{
				// Error

				// Clear

				return false;
			}
		}

		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Destroy a scene
////////////////////////////////////////////////////////////
void SceneDestroy(struct SceneType * Scene)
{
	// Destroy entity manager
	EntityManagerDestroy(Scene->EntityManager);

	// Destroy the octree
	OctreeDestroy(Scene->Octree);
}
