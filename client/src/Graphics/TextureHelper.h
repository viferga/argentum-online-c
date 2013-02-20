#ifndef GRAPHICS_TEXTUREHELPER_H
#define GRAPHICS_TEXTUREHELPER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#if defined(TEXTURE_HELPER_READ_IMPL)
#	define STBI_HEADER_FILE_ONLY
#	include <Graphics/TextureHelper.c>
#elif defined(TEXTURE_HELPER_WRITE_IMPL)
#	define STB_IMAGE_WRITE_IMPLEMENTATION
#	include <Graphics/TextureHelper.c>
#elif defined(TEXTURE_HELPER_WRITE_READ_IMPL)
#	define STBI_HEADER_FILE_ONLY
#	define STB_IMAGE_WRITE_IMPLEMENTATION
#	include <Graphics/TextureHelper.c>
#endif

#if defined(TEXTURE_HELPER_DXT_IMPL)
#	define STB_DXT_IMPLEMENTATION
#	include <Graphics/TextureHelper.c>
#endif

#endif // GRAPHICS_TEXTUREHELPER_H
