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

#ifndef	PLUGIN_LOADER_H
#define PLUGIN_LOADER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <DataType/HashMap.h>
#include <DataType/List.h>

#include <Plugin/Plugin.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
enum PluginLoaderTypeInfo
{
	PLUGIN_LOADER_TYPE_LIBRARY =	0x00,
	PLUGIN_LOADER_TYPE_SCRIPT =		0x01,

	PLUGIN_LOADER_TYPE_SIZE,
	PLUGIN_LOADER_TYPE_INVALID
};

typedef uinteger PluginLoaderTypeInfo;

typedef void * PluginLoaderImplResourceType;

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct PluginLoaderType
{
	bool (*Initialize)(struct PluginLoaderType *);
	void (*Destroy)(struct PluginLoaderType *);
	bool (*Load)(struct PluginLoaderType *, PluginId, PluginLoaderImplResourceType *);
	bool (*LoadPath)(struct PluginLoaderType *, const char *, List);
	bool (*Register)(struct PluginLoaderType *, PluginLoaderImplResourceType, struct PluginType *);
	bool (*Unload)(struct PluginLoaderType *, PluginLoaderImplResourceType);
	void (*Clear)(struct PluginLoaderType *);

	bool Initialized;

	HashMap ResourceList;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize plugin loader
////////////////////////////////////////////////////////////
bool PluginLoaderInitialize();

////////////////////////////////////////////////////////////
/// Destroy plugin loader
////////////////////////////////////////////////////////////
void PluginLoaderDestroy();

////////////////////////////////////////////////////////////
/// Load a plugin from plugin loader
////////////////////////////////////////////////////////////
bool PluginLoaderLoad(PluginId Id, struct PluginType * Plugin);

////////////////////////////////////////////////////////////
/// Load a whole path of plugins from plugin loader
////////////////////////////////////////////////////////////
bool PluginLoaderLoadPath(const char * Path, List LoadedIdList);

////////////////////////////////////////////////////////////
/// Unload a plugin from plugin loader
////////////////////////////////////////////////////////////
void PluginLoaderUnload(PluginId Id);

////////////////////////////////////////////////////////////
/// Clear all plugins from plugin loader
////////////////////////////////////////////////////////////
void PluginLoaderClear();

#endif // PLUGIN_LOADER_H
