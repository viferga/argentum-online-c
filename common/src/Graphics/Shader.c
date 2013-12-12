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
#include <Graphics/Shader.h>
#include <Graphics/ShaderLoader.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////
/*
struct ShaderType * ShaderCreate(uint32 Type, char * Path)
{
	struct ShaderType * Shader = (struct Shader*)Allocate(sizeof(struct Shader));

	if (Shader)
	{
		ShaderInitialize(Shader, Type);

		if (ShaderLoadFromFile(Shader, Type, Path))
		{
			ShaderCompile(Shader);

			return Shader;
		}
	
		// Couldn't read shader, destroy it
		ShaderDestroy(Shader);
	}

	return NULL;
}

void ShaderInitialize(struct ShaderType * Shader, uint32 Type)
{
	if (Shader)
	{
		Shader->Type	 = Type;
		Shader->Compiled = false;
#	ifdef RENDER_SYSTEM_OPENGL && PIPELINE_SYSTEM_TYPE == RENDER_PIPELINE_PROGRAMMABLE
		Shader->Id		 = glCreateShaderObjectARB(Type);
#	else
		Shader->Id		 = 0;
#	endif
	}
}

void ShaderDestroy(struct ShaderType * Shader)
{
	if (Shader)
	{
		if (Shader->Id != 0)
		{
#	ifdef RENDER_SYSTEM_OPENGL && PIPELINE_SYSTEM_TYPE == RENDER_PIPELINE_PROGRAMMABLE
		glDeleteShaderObjectARB(Shader->Id);
#	endif
		}

		Deallocate(Shader);
	}
}

void ShaderSetSource(struct ShaderType * Shader, char * Source)
{
	if (Shader && !Shader->Compiled)
	{
#	ifdef RENDER_SYSTEM_OPENGL && PIPELINE_SYSTEM_TYPE == RENDER_PIPELINE_PROGRAMMABLE
		// Check version
		// ..

		glShaderSourceARB(Shader->Id, 1, &Source, NULL);
#	endif
	}
}

bool ShaderCompile(ShaderType * Shader)
{
	if (!Shader->Compiled)
	{
#	ifdef RENDER_SYSTEM_OPENGL && PIPELINE_SYSTEM_TYPE == RENDER_PIPELINE_PROGRAMMABLE
		GLint Result;

		glCompileShaderARB(Shader->Id);

		glGetObjectParameterivARB(Shader->Id, GL_OBJECT_COMPILE_STATUS_ARB, &Result);

		if (!Result)
		{
			GLint Length;
			char * Buffer;
			GLsizei FinalLength;

			glGetObjectParameterivARB(Shader->Id, GL_OBJECT_INFO_LOG_LENGTH_ARB, &Length);

			Buffer = (char*)Allocate(sizeof(char) * Length);

			DeviceGetInfoLogARB(Shader->Id, Length, &FinalLength, Buffer);

			// ErrorMessage("Invalid shader compilation %s\n", Buffer);

			Deallocate(Buffer);

			return false;
		}

		return true;
#endif
	}

	return false;
}
*/
