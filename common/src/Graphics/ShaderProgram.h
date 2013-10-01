#ifndef GRAPHICS_SHADERPROGRAM_H
#define GRAPHICS_SHADERPROGRAM_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/OpenGLDefinitions.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct ShaderProgram
{
	GLhandleARB Id;
	GLhandleARB VertexShader;
	GLhandleARB FragmentShader;
	uint32		Type;
	uint8		Shader[1];
};

struct ShaderProgram * ShaderCreate(char * VertexShaderPath, char * FragmentShaderPath);

void ShaderDestroy(struct ShaderProgram * Program);

void ShaderEnable(struct ShaderProgram * Program);

void ShaderDisable(struct ShaderProgram * Program);

#endif // GRAPHICS_SHADERPROGRAM_H
