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

#ifndef SCENE_TERRAINLOADER_H
#define SCENE_TERRAINLOADER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Scene/Terrain.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
#define TERRAIN_LOAD_FROM_FILE		0x00
#define TERRAIN_LOAD_FROM_MEMORY	0x01
#define TERRAIN_LOAD_MODE			TERRAIN_LOAD_FROM_FILE

////////////////////////////////////////////////////////////
/// Load the terrain from file
////////////////////////////////////////////////////////////
bool TerrainLoadFromFile(struct TerrainType * Terrain, char * Path);

////////////////////////////////////////////////////////////
/// Load the terrain from memory
////////////////////////////////////////////////////////////
bool TerrainLoadFromMemory(struct TerrainType * Terrain, uint8 * Data, uint32 Size);

#endif // SCENE_TERRAINLOADER_H