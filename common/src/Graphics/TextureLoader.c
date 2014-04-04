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
#include <Graphics/TextureLoader.h>

#ifndef TEXTURE_HELPER_READ_IMPL
#	define TEXTURE_HELPER_READ_IMPL
#	include <Graphics/TextureHelper.h>
#endif
#include <System/Error.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
/// Load pixels from an image file
////////////////////////////////////////////////////////////
bool TextureLoadFromFile(char * Filename, struct Texture * TextureData)
{
    // Load the image and get a pointer to the pixels in memory
    int32 Width, Height, Channels;
    uint8 * PixelsPtr = stbi_load(Filename, &Width, &Height, &Channels, TEXTURE_LOAD_RGBA);

    if (PixelsPtr)
    {
        // Copy the loaded pixels to the pixel buffer
		TextureData->Pixels = (struct Color4ub *)(MemoryAllocate(Width * Height * sizeof(struct Color4ub)));
        MemoryCopy(TextureData->Pixels, PixelsPtr, Width * Height * sizeof(struct Color4ub));

        TextureData->Width = Width;
        TextureData->Height = Height;

        // Free the loaded pixels (they are now in our own pixel buffer)
        MemoryDeallocate(PixelsPtr);

        return true;
    }
    else
    {
        // Error, failed to load the image
		MessageError("TextureLoadFromFile", "Failed to load image %s. Reason: %s.", Filename, stbi_failure_reason());
        return false;
    }
}

////////////////////////////////////////////////////////////
/// Load pixels from an image file
////////////////////////////////////////////////////////////
bool TextureLoadFromFileEx(char * Filename, struct Texture * TextureData, struct Rect * SubTexture)
{
    // Load the image and get a pointer to the pixels in memory
    int32 Width, Height, Channels;
    
	uint8 * PixelsPtr = stbi_load(Filename, &Width, &Height, &Channels, TEXTURE_LOAD_RGBA);

    if (PixelsPtr)
    {
		int32 x0, x1, y0, y1;
		int32 SubWidth = SubTexture->Right - SubTexture->Left;
		int32 SubHeight = SubTexture->Bottom - SubTexture->Top;

        // Copy the loaded pixels to the pixel buffer
		TextureData->Pixels = (struct Color4ub *)(MemoryAllocate(SubWidth * SubHeight * sizeof(struct Color4ub)));
        
		for (x0 = 0, x1 = (SubTexture->Left * 4); x0 < SubWidth && x1 < (Width * 4); x0++, x1+=4)
		{
			for (y0 = 0, y1 = (SubTexture->Top * 4); y0 < SubHeight && y1 < (Height * 4); y0++, y1+=4)
			{
				uint32 Position0 = x0 + y0 * SubWidth;
				uint32 Position1 = x1 + y1 * Width;

				TextureData->Pixels[Position0].r = PixelsPtr[Position1];
				TextureData->Pixels[Position0].g = PixelsPtr[Position1 + 1];
				TextureData->Pixels[Position0].b = PixelsPtr[Position1 + 2];
				TextureData->Pixels[Position0].a = PixelsPtr[Position1 + 3];
			}
		}

        TextureData->Width = SubWidth;
        TextureData->Height = SubHeight;

        // Free the loaded pixels (they are now in our own pixel buffer)
        MemoryDeallocate(PixelsPtr);

        return true;
    }
    else
    {
        // Error, failed to load the image
		MessageError("TextureLoadFromFile", "Failed to load image %s. Reason: %s.", Filename, stbi_failure_reason());
        return false;
    }
}

////////////////////////////////////////////////////////////
/// Load pixels from an image file in memory
////////////////////////////////////////////////////////////
bool TextureLoadFromMemory(uint8 * Data, int32 SizeInBytes, struct Texture * TextureData)
{
    // Load the image and get a pointer to the pixels in memory
    int32 Width, Height, Channels;
    uint8 * PixelsPtr = stbi_load_from_memory(Data, SizeInBytes, &Width, &Height, &Channels, TEXTURE_LOAD_RGBA);

    if (PixelsPtr)
    {

        // Copy the loaded pixels to the pixel buffer
        TextureData->Pixels = (struct Color4ub *)(MemoryAllocate(Width * Height * sizeof(struct Color4ub)));
        MemoryCopy(TextureData->Pixels, PixelsPtr, Width * Height * sizeof(struct Color4ub));

        TextureData->Width = Width;
        TextureData->Height = Height;

        // Free the loaded pixels (they are now in our own pixel buffer)
        MemoryDeallocate(PixelsPtr);

        return true;
    }
    else
    {
        // Error, failed to load the image
		MessageError("TextureLoadFromFile", "Failed to load image from memory. Reason: %s", stbi_failure_reason());
        return false;
    }
}
