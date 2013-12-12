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
#include <Graphics/ShaderProgram.h>
#include <Graphics/ShaderLoader.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

struct ShaderProgram * ShaderCreate(char * VertexShaderPath, char * FragmentShaderPath)
{
	struct ShaderProgram * Program = (struct ShaderProgram*)malloc(sizeof(struct ShaderProgram));

	if (Program)
	{
		if (ShaderProgramLoad(&Program->VertexShader, GL_VERTEX_SHADER, VertexShaderPath) &&
			ShaderProgramLoad(&Program->FragmentShader, GL_FRAGMENT_SHADER, FragmentShaderPath))
		{
			Program->ShaderId = glCreateProgramObjectARB();

			glAttachObjectARB(Program->ShaderId, Program->VertexShader);
			glAttachObjectARB(Program->ShaderId, Program->FragmentShader);
				
			glLinkProgramARB(Program->ShaderId);

			return Shader;
		}

		// Couldn't read shader, destroy it
		ShaderDestroy(Program);

		return NULL;
	}
}

void ShaderDestroy(struct ShaderProgram * Program)
{
	if (Program)
	{
		//deatach, unlink, destroy
		glDetachObjectARB(Program->ShaderId, Program->VertexShader);
		glDetachObjectARB(Program->ShaderId, Program->FragmentShader);

		glDeleteObjectARB(Program->ShaderId);

		Delete(Program);
	}
}

void ShaderEnable(struct ShaderProgram * Program)
{
	glUseProgramObjectARB(Program->ShaderId);
}

void ShaderDisable(struct ShaderProgram * Program)
{
	glUseProgramObjectARB(0);
}
