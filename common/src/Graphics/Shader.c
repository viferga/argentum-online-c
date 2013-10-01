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
