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
#include <Graphics/ShaderLoader.h>
#include <System/Memory/General.h>
#include <System/IOHelper.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
/*
bool ShaderLoadFromFile(struct ShaderType * Shader, uint32 Type, char * FilePath)
{
	FILE * File;
	uint32 Size;
	char * Buffer;

	if (!fopen(&File, FilePath, "rb"))
	{
		// Couldn't open the file
		return false;
	}

	fseek(File, 0, SEEK_END);

	Size = ftell(File);

	fseek(File, 0, SEEK_SET);

	Buffer = (char*)Allocate(sizeof(char) * Size);

	if (!Buffer)
	{
		// Couldn't alloc memory buffer
		return false;
	}

	if (!fread(Buffer, sizeof(char), Size, File))
	{
		// Error when reading from file
		Deallocate(Buffer);
		return false;
	}

	fclose(File);

	ShaderSetSource(Shader, Buffer);
	
	Deallocate(Buffer);

	return true;
}

bool ShaderLoadFromMemory(struct ShaderType * Shader, uint32 Type, uint8 * Data, uint32 Size)
{
	// todo
	return false;
}
*/