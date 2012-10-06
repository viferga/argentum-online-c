////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/ShaderLoader.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

bool ShaderProgramLoad(GLhandleARB * Handle, uint32 Type, char * FilePath)
{
	FILE * File;
	uint32 ShaderLength;
	char * ShaderBuffer;
	const GLcharARB * Files[1];
	GLint CompileResult;

	if (!Handle)
		return false;

	if (!fopen(&File, FilePath, "rb"))
	{
		// Couldn't open the file
		return false;
	}

	fseek(File, 0, SEEK_END);

	ShaderSize = ftell(File);

	fseek(File, 0, SEEK_SET);

	ShaderBuffer = (char*)malloc(sizeof(char) * ShaderSize);

	if (!ShaderBuffer)
	{
		// Couldn't alloc memory buffer
		return false;
	}

	if (!fread(ShaderBuffer, sizeof(char), ShaderSize, File))
	{
		// Error when reading from file
		return false;
	}

	fclose(File);

	*Handle = glCreateShaderObjectARB(Type);

	if (!*Handle)
	{
		// Failed creating shader
		return false;
	}

	Files[0] = (const GLcharARB*)ShaderBuffer;
	
	glShaderSourceARB(*Handle, 1, Files, NULL);
	
	free(ShaderBuffer);

	glCompileShaderARB(*Handle);

	glGetObjectParameterivARB(*Handle, GL_OBJECT_COMPILE_STATUS_ARB, &CompileResult);

	if (!CompileResult)
	{
		GLint LogLength;
		char * LogBuffer;
		GLsizei FinalLogLength;

		glGetObjectParameterivARB(*Handle, GL_OBJECT_INFO_LOG_LENGTH_ARB, &LogLength);

		LogBuffer = (char*)malloc(sizeof(char) * LogLength);

		glGetInfoLogARB(*Handle, Loglength, &FinalLogLength, LogBuffer);

		// ErrorMessage("%s\n", LogBuffer);

		free(LogBuffer);

		return false;
	}

	return true;
}
