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
#include <System/Library.h>
#include <Plugin/PluginLoaderImplLibrary.h>

#include <stdio.h> // sprintf

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
struct PluginLoaderType PluginLoaderImplLibrary = {
	TypeInit(Initialize, &PluginLoaderImplLibraryInitialize),
	TypeInit(Destroy, &PluginLoaderImplLibraryDestroy),
	TypeInit(Load, &PluginLoaderImplLibraryLoad),
	TypeInit(LoadPath, &PluginLoaderImplLibraryLoadPath),
	TypeInit(Register, &PluginLoaderImplLibraryRegister),
	TypeInit(Unload, &PluginLoaderImplLibraryUnload),
	TypeInit(Clear, &PluginLoaderImplLibraryClear),
	TypeInit(Initialized, false),
	TypeInit(ResourceList, NULL)
};

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////

// ...

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Get default plugin loader library implementation
////////////////////////////////////////////////////////////
struct PluginLoaderType * PluginLoaderImplLibraryGet()
{
	return &PluginLoaderImplLibrary;
}

////////////////////////////////////////////////////////////
/// Initialize library plugin loader
////////////////////////////////////////////////////////////
bool PluginLoaderImplLibraryInitialize(struct PluginLoaderType * PluginLoaderImpl)
{
	
	// ..

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy library plugin loader
////////////////////////////////////////////////////////////
void PluginLoaderImplLibraryDestroy(struct PluginLoaderType * PluginLoaderImpl)
{
	// ..

}

////////////////////////////////////////////////////////////
/// Load a plugin from library plugin loader
////////////////////////////////////////////////////////////
bool PluginLoaderImplLibraryLoad(struct PluginLoaderType * PluginLoaderImpl, PluginId Id, PluginLoaderImplResourceType * Impl)
{
	PluginId LibraryId;

	// Generate library with extension name
	sprintf(LibraryId, "%s%s", Id, LibraryExtension());

	// Load the library
	*Impl = (PluginLoaderImplResourceType)LibraryLoad(LibraryId, LIBRARY_FLAGS_BIND_LAZY | LIBRARY_FLAGS_BIND_LOCAL);

	return (*Impl != NULL);
}

////////////////////////////////////////////////////////////
/// Load a whole path of plugins from library plugin loader
////////////////////////////////////////////////////////////
bool PluginLoaderImplLibraryLoadPath(struct PluginLoaderType * PluginLoaderImpl, const char * Path, List LoadedIdList)
{

	return false;
}

////////////////////////////////////////////////////////////
/// Register library from plugin loader to plugin handle
////////////////////////////////////////////////////////////
bool PluginLoaderImplLibraryRegister(struct PluginLoaderType * PluginLoaderImpl, PluginLoaderImplResourceType Impl, struct PluginType * Plugin)
{
	LibrarySymbolType Address;

	if (LibrarySymbol((LibraryType *)Impl, (LibrarySymbolNameType)Plugin->Connector.Name(), &Address))
	{
		// Bind connector
		if (Plugin->Connector.Bind(Plugin, (ConnectorAddress)Address))
		{
			return Plugin->Connector.Invoke(Plugin);
		}
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Unload a plugin from library plugin loader
////////////////////////////////////////////////////////////
bool PluginLoaderImplLibraryUnload(struct PluginLoaderType * PluginLoaderImpl, PluginLoaderImplResourceType Impl)
{
	// Unload the library
	LibraryUnload((LibraryType *)Impl);

	return true;
}

////////////////////////////////////////////////////////////
/// Clear all plugins from library plugin loader
////////////////////////////////////////////////////////////
void PluginLoaderImplLibraryClear(struct PluginLoaderType * PluginLoaderImpl)
{

}
