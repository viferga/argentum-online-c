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
