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
#include <World/Terrain.h>
#include <Graphics/Device.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
const struct ComponentRenderType ComponentTerrainRenderAttr = {
	TypeInit(Draw, &TerrainRender)
};

const struct ComponentImplType ComponentTerrainRenderImpl = {
	ExprInit(Base, TypeInit(Create, &TerrainRenderCreate), TypeInit(Destroy, &TerrainRenderDestroy)),
	TypeInit(Type, COMPONENT_TYPE_RENDER),
	UnionInit(Attributtes, Render, &ComponentTerrainRenderAttr)
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize terrain render components
////////////////////////////////////////////////////////////
bool TerrainFactoryInitializeRender()
{
	if (!EntityFactoryCreateComponents(TerrainFactoryGet(),
		COMPONENT_DATA_RENDER, sizeof(struct TerrainComponentRenderData)))
	{
		// Error: Invalid render allocation
		return false;
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy render component pool of terrain factory
////////////////////////////////////////////////////////////
void TerrainFactoryDestroyRender()
{
	// Destroy render components
	EntityFactoryDestroyComponents(TerrainFactoryGet(), COMPONENT_DATA_RENDER);
}

////////////////////////////////////////////////////////////
/// Create render component in a entity terrain
////////////////////////////////////////////////////////////
struct EntityType * TerrainRenderCreate(struct EntityType * Entity)
{
	if (Entity)
	{
		// Obtain render component data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataRender(Render, struct TerrainComponentRenderData);


        // ...


		return Entity;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Initialize terrain render properties
////////////////////////////////////////////////////////////
struct EntityType * TerrainRenderInitialize(struct EntityType * Entity /*, ... */ )
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataRender(Render, struct TerrainComponentRenderData);


		// ...


	}

	return Entity;
}

////////////////////////////////////////////////////////////
/// Destroy a terrain render component
////////////////////////////////////////////////////////////
void TerrainRenderDestroy(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get render component
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataRender(Render, struct TerrainComponentRenderData);


		// ...


	}
}

////////////////////////////////////////////////////////////
/// Render a terrain
////////////////////////////////////////////////////////////
void TerrainRender(struct EntityType * Entity)
{
	if (Entity)
	{
		// Get base component and obtain data reference
		struct ComponentType * Base = EntityComponentBase(Entity);
		struct TerrainComponentBaseData * BaseData = ComponentDataBase(Base, struct TerrainComponentBaseData);

		// Get render component and obtain data reference
		struct ComponentType * Render = EntityComponentRender(Entity);
		struct TerrainComponentRenderData * RenderData = ComponentDataRender(Render, struct TerrainComponentRenderData);

		// Get transform component and obtain data reference
		struct ComponentType * Transform = EntityComponentTransform(Entity);
		struct ComponentTransformData * TransformData = ComponentDataTransform(Transform);

		// Get collision sphere component and obtain data reference
		struct ComponentType * Collision = EntityComponentCollision(Entity);
        struct TerrainComponentCollisionData * CollisionData = ComponentDataCollision(Collision, struct TerrainComponentCollisionData);


        // ...


	}
}
