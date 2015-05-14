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
#include <Plugin/PluginInterface.h>

#include <System/IOHelper.h> // todo: refactor into String module

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct PluginDescriptorType
{
	uint32									API;		//< Plugin API version
	PluginDescriptorName					File;		//< File from plugin was build

	struct
	{
		PluginProgrammingLanguageType		Type;		//< Programming language plugin is coded
		PluginProgrammingLanguageVersion	Version;	//< Programming language version plugin is coded
	} Language;

	struct
	{
		PluginDescriptorName				Name;		//< Name of plugin
		uint32								Version;	//< Version of plugin

	} PluginInfo;
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initializes a custom descriptor for a plugin
////////////////////////////////////////////////////////////
PluginDescriptorType * PluginInterfaceDescriptorCreate(PluginDescriptorType * Descriptor,
	uint32 API, PluginDescriptorFile File, PluginProgrammingLanguageType LanguageType,
	PluginProgrammingLanguageVersion LanguageVersion, PluginDescriptorName Name, uint32 Version)
{
	if (Descriptor)
	{
		Descriptor->API = API;
		//strncpy(Descriptor->File, File, PLUGIN_DESCRIPTOR_FILE_LENGTH);
		strcpy(Descriptor->File, File);
		Descriptor->Language.Type = LanguageType;
		Descriptor->Language.Version = LanguageVersion;
		//strncpy(Descriptor->PluginInfo.Name, Name, PLUGIN_DESCRIPTOR_NAME_LENGTH);
		strcpy(Descriptor->PluginInfo.Name, Name);
		Descriptor->PluginInfo.Version = Version;
	}

	return Descriptor;
}