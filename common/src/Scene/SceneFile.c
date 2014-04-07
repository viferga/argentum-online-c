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
#include <Scene/SceneFile.h>


bool SceneLoadDescriptor(struct SceneDescriptorChunk * Descriptor, uint8 * Buffer, uint32 Size)
{
	uint32 i;

	// Read descriptor info
	Descriptor->Info.Width = BufferRead(uint32, Buffer);
	Descriptor->Info.Height = BufferRead(uint32, Buffer);
	
	for (i = 0; i < Width * 
	
	return false;
}

bool SceneStoreDescriptor(struct SceneDescriptorChunk * Descriptor, uint8 * Buffer, uint32 * Size)
{

	return false;
}

bool SceneLoadChunk(struct SceneChunk * Chunk, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneStoreChunk(struct SceneChunk * Chunk, uint8 * Buffer, uint32 * Size)
{

	return false;
}

bool SceneLoadChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneStoreChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}

// Generic tables loading

bool SceneLoadTerrainChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneLoadTriggerChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneLoadModelChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneLoadLightChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

// Generic tables storing

bool SceneStoreTerrainChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}

bool SceneStoreTriggerChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}

bool SceneStoreModelChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}

bool SceneStoreLightChunkTable(struct SceneEntityChunkTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}

// Independent tables loading

bool SceneLoadTriggerRenderTable(struct SceneTriggerRenderTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneLoadModelCollisionTable(struct SceneModelCollisionTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneLoadModelPhysicsTable(struct SceneModelPhysicsTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneLoadModelRenderTable(struct SceneModelRenderTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

bool SceneLoadLightRenderTable(struct SceneLightRenderTable * Table, uint8 * Buffer, uint32 Size)
{

	return false;
}

// Independent tables storing

bool SceneStoreTriggerRenderTable(struct SceneTriggerRenderTable * Table, uint8 * Buffer, uint32 * Size)
{
	
	return false;
}

bool SceneStoreModelCollisionTable(struct SceneModelCollisionTable * Table, uint8 * Buffer, uint32 * Size)
{
	
	return false;
}

bool SceneStoreModelPhysicsTable(struct SceneModelPhysicsTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}

bool SceneStoreModelRenderTable(struct SceneModelRenderTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}

bool SceneStoreLightRenderTable(struct SceneLightRenderTable * Table, uint8 * Buffer, uint32 * Size)
{

	return false;
}
