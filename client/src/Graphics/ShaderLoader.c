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