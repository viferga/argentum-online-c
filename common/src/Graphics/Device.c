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
#include <Graphics/Device.h>
#include <Graphics/StatesManager.h>
#include <Graphics/MatrixStack.h>
#include <System/Error.h>
#include <System/IOHelper.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#if PLATFORM_TYPE == PLATFORM_WINDOWS_NT
#	include <windows.h>
	typedef HMODULE DeviceLibraryHandle;
#elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
#	include <dlfcn.h>
	typedef void* DeviceLibraryHandle;
#elif PLATFORM_TYPE == PLATFORM_MACOS
#	include <Carbon/Carbon.h>
	typedef struct {
		CFBundleRef Bundle;
		CFURLRef	BundleURL;
	} DeviceLibraryHandle;
#else
	typedef int8 DeviceLibraryHandle;
#endif

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct DeviceInfoType	DeviceInfoImpl;
struct DeviceExtType	DeviceExtImpl;
DeviceLibraryHandle		LibHandle;
struct StatesStack		StatesManager;
struct MatrixStack *	MatrixRenderStack = NULL;
struct VideoMode *		VideoModePtr = NULL;

#if PLATFORM_TYPE == PLATFORM_WINDOWS_NT

////////////////////////////////////////////////////////////
// Internal Data
////////////////////////////////////////////////////////////
HGLRC DeviceGLContext = NULL;	///< OpenGL rendering context associated to the HDC

////////////////////////////////////////////////////////////
/// Initialize current device (loads extensions and context)
////////////////////////////////////////////////////////////
void DeviceCreate(ContextType Target, struct VideoMode * Mode, struct WindowSettings * Params)
{
	int BestFormat, Color, Score;
	PIXELFORMATDESCRIPTOR ActualFormat;
	HGLRC CurrentContext;

    // Let's find a suitable pixel format -- first try with antialiasing
    BestFormat = 0;
    if (Params->AntialiasingLevel > 0)
    {
        // Define the basic attributes we want for our window
        int IntAttributes[] =
        {
            WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
		    WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
		    WGL_ACCELERATION_ARB,   WGL_FULL_ACCELERATION_ARB,
		    WGL_DOUBLE_BUFFER_ARB,  GL_TRUE,
            WGL_SAMPLE_BUFFERS_ARB, (Params->AntialiasingLevel ? GL_TRUE : GL_FALSE),
		    WGL_SAMPLES_ARB,        Params->AntialiasingLevel,
		    0,                      0
        };

        // Let's check how many formats are supporting our requirements
        int   Formats[128];
	    UINT  NbFormats;
	    float FloatAttributes[] = {0, 0};
	    bool  IsValid = DeviceExtImpl.wglChoosePixelFormatARB(Target, IntAttributes, FloatAttributes, sizeof(Formats) / sizeof(*Formats), Formats, &NbFormats) != 0;
        if (!IsValid || (NbFormats == 0))
        {
            if (Params->AntialiasingLevel > 2)
            {
                // No format matching our needs : reduce the multisampling level
				MessageError("CreateContext", "Failed to find a pixel format supporting %u antialiasing levels ; trying with 2 levels.", Params->AntialiasingLevel);

                Params->AntialiasingLevel = IntAttributes[1] = 2;
	            IsValid = DeviceExtImpl.wglChoosePixelFormatARB(Target, IntAttributes, FloatAttributes, sizeof(Formats) / sizeof(*Formats), Formats, &NbFormats) != 0;
            }

            if (!IsValid || (NbFormats == 0))
            {
                // Cannot find any pixel format supporting multisampling ; disabling antialiasing
                MessageError("CreateContext", "Failed to find a pixel format supporting antialiasing ; antialiasing will be disabled.");
                Params->AntialiasingLevel = 0;
            }
        }

        // Get the best format among the returned ones
        if (IsValid && (NbFormats > 0))
        {
            int  BestScore = 0xFFFF;
            UINT i		   = 0;
            for (i = 0; i < NbFormats; ++i)
            {
                // Get the current format's attributes
                PIXELFORMATDESCRIPTOR Attribs;
                Attribs.nSize    = sizeof(PIXELFORMATDESCRIPTOR);
                Attribs.nVersion = 1;
                DescribePixelFormat(Target, Formats[i], sizeof(PIXELFORMATDESCRIPTOR), &Attribs);

                // Evaluate the current configuration
                Color = Attribs.cRedBits + Attribs.cGreenBits + Attribs.cBlueBits + Attribs.cAlphaBits;
                Score = SettingsEvaluateConfig(Mode, Params, Color,
											   Attribs.cDepthBits, Attribs.cStencilBits, Params->AntialiasingLevel);

                // Keep it if it's better than the current best
                if (Score < BestScore)
                {
                    BestScore  = Score;
                    BestFormat = Formats[i];
                }
            }
        }
    }

    // Find a pixel format with no antialiasing, if not needed or not supported
    if (BestFormat == 0)
    {
        // Setup a pixel format descriptor from the rendering settings
        PIXELFORMATDESCRIPTOR PixelDescriptor;
        ZeroMemory(&PixelDescriptor, sizeof(PIXELFORMATDESCRIPTOR));
        PixelDescriptor.nSize        = sizeof(PIXELFORMATDESCRIPTOR);
        PixelDescriptor.nVersion     = 1;
        PixelDescriptor.iLayerType   = PFD_MAIN_PLANE;
        PixelDescriptor.dwFlags      = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        PixelDescriptor.iPixelType   = PFD_TYPE_RGBA;
        PixelDescriptor.cColorBits   = (BYTE)(Mode->BitsPerPixel);
        PixelDescriptor.cDepthBits   = (BYTE)(Params->DepthBits);
        PixelDescriptor.cStencilBits = (BYTE)(Params->StencilBits);

        // Get the pixel format that best matches our requirements
        BestFormat = ChoosePixelFormat(Target, &PixelDescriptor);
        if (BestFormat == 0)
        {
            MessageError("CreateContext", "Failed to find a suitable pixel format for device context -- cannot create OpenGL context.");
            return;
        }
    }

    // Extract the depth and stencil bits from the chosen format
    ActualFormat.nSize    = sizeof(PIXELFORMATDESCRIPTOR);
    ActualFormat.nVersion = 1;
    DescribePixelFormat(Target, BestFormat, sizeof(PIXELFORMATDESCRIPTOR), &ActualFormat);
    Params->DepthBits   = ActualFormat.cDepthBits;
    Params->StencilBits = ActualFormat.cStencilBits;

    // Set the chosen pixel format
    if (!SetPixelFormat(Target, BestFormat, &ActualFormat))
    {
        MessageError("CreateContext", "Failed to set pixel format for device context -- cannot create OpenGL context.");
        return;
    }

    // Create the OpenGL context from the device context
    DeviceGLContext = wglCreateContext(Target);
    if (DeviceGLContext == NULL)
    {
        MessageError("CreateContext", "Failed to create an OpenGL context for this window.");
        return;
    }

    // Share display lists with other contexts
    CurrentContext = wglGetCurrentContext();
    if (CurrentContext)
        wglShareLists(CurrentContext, DeviceGLContext);

    // Activate the context
    DeviceSetRenderTarget(Target);

    // Enable multisampling
    if (Params->AntialiasingLevel > 0)
        glEnable(GL_MULTISAMPLE_ARB);

	// Update video mode
	VideoModePtr = Mode;

	// Initialize device
	DeviceInitialize();
}

////////////////////////////////////////////////////////////
/// Destroy current device (delete extensions and context)
////////////////////////////////////////////////////////////
void DeviceDestroy()
{
	// Destroy render stack
	StackDestroy(MatrixRenderStack);

	// Destroy device context
	if (DeviceGLContext)
	{
		wglDeleteContext(DeviceGLContext);
		DeviceGLContext = NULL;
	}

	// Deallocate extensions
	MemoryDeallocate(DeviceInfoImpl.Extensions);
}

////////////////////////////////////////////////////////////
/// Check if the current context is created
////////////////////////////////////////////////////////////
bool DeviceContextValid()
{
	return (DeviceGLContext != NULL);
}

////////////////////////////////////////////////////////////
/// Check if there's an active context on the current thread
////////////////////////////////////////////////////////////
bool DeviceContextActive()
{
    return (wglGetCurrentContext() != NULL);
}

////////////////////////////////////////////////////////////
/// Enable / disable vertical synchronization
////////////////////////////////////////////////////////////
void DeviceUseVerticalSync(bool Enabled)
{
    DeviceExtImpl.wglSwapIntervalEXT(Enabled ? 1 : 0);
}

////////////////////////////////////////////////////////////
/// Set the render context associated to window context
////////////////////////////////////////////////////////////
void DeviceSetRenderTarget(ContextType Target)
{
	if (Target != NULL)
	{
		if (wglGetCurrentContext() != DeviceGLContext)
		{
			wglMakeCurrent(Target, DeviceGLContext);
		}
	}
	else
	{
        if (wglGetCurrentContext() == DeviceGLContext)
            wglMakeCurrent(NULL, NULL);
	}
}

#endif // WIN32

////////////////////////////////////////////////////////////
/// Reset current device
////////////////////////////////////////////////////////////
void DeviceReset()
{
	// Reset the current viewport
	glViewport(0, 0, VideoModePtr->Width, VideoModePtr->Height);
}

////////////////////////////////////////////////////////////
/// Clear current device
////////////////////////////////////////////////////////////
void DeviceClear(bool Depth, bool Stencil)
{
	// Reset device first
	DeviceReset();

	// Clear device
	if (Depth == true)
	{
		if (Stencil == true)
		{
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		}
		else
		{
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		}
	}
	else
	{
		glClear(GL_COLOR_BUFFER_BIT);
	}
}

////////////////////////////////////////////////////////////
// Return binding constant associated to the texture target
////////////////////////////////////////////////////////////
uint32 DeviceBindingConst(uint32 Target)
{
	switch (Target)
	{
		case GL_TEXTURE_1D :
			return GL_TEXTURE_BINDING_1D;

		case GL_TEXTURE_2D :
			return GL_TEXTURE_BINDING_2D;

		case GL_TEXTURE_3D :
			return GL_TEXTURE_BINDING_3D;
/*
		case GL_TEXTURE_1D_ARRAY :
			return GL_TEXTURE_BINDING_1D_ARRAY;

		case GL_TEXTURE_2D_ARRAY :
			return GL_TEXTURE_BINDING_2D_ARRAY;

		case GL_TEXTURE_RECTANGLE :
			return GL_TEXTURE_BINDING_RECTANGLE;

		case GL_TEXTURE_BUFFER :
			return GL_TEXTURE_BINDING_BUFFER;

		case GL_TEXTURE_CUBE_MAP :
			return GL_TEXTURE_BINDING_CUBE_MAP;

		case GL_TEXTURE_CUBE_MAP_ARRAY :
			return GL_TEXTURE_BINDING_CUBE_MAP_ARRAY;

		case GL_TEXTURE_2D_MULTISAMPLE :
			return GL_TEXTURE_BINDING_2D_MULTISAMPLE;

		case GL_TEXTURE_2D_MULTISAMPLE_ARRAY :
			return GL_TEXTURE_BINDING_2D_MULTISAMPLE_ARRAY;
*/
	}

	return 0;
}

////////////////////////////////////////////////////////////
/// Check the last device error
////////////////////////////////////////////////////////////
void DeviceCheckError(char * File, uint32 Line)
{
    // Get the last error
    GLenum ErrorCode = glGetError();

    if (ErrorCode != GL_NO_ERROR)
    {
        char * Error = "unknown error";
        char * Desc  = "no description";

        // Decode the error code
        switch (ErrorCode)
        {
            case GL_INVALID_ENUM :
            {
                Error = "GL_INVALID_ENUM";
                Desc  = "an unacceptable value has been specified for an enumerated argument";
                break;
            }

            case GL_INVALID_VALUE :
            {
                Error = "GL_INVALID_VALUE";
                Desc  = "a numeric argument is out of range";
                break;
            }

            case GL_INVALID_OPERATION :
            {
                Error = "GL_INVALID_OPERATION";
                Desc  = "the specified operation is not allowed in the current state";
                break;
            }

            case GL_STACK_OVERFLOW :
            {
                Error = "GL_STACK_OVERFLOW";
                Desc  = "this command would cause a stack overflow";
                break;
            }

            case GL_STACK_UNDERFLOW :
            {
                Error = "GL_STACK_UNDERFLOW";
                Desc  = "this command would cause a stack underflow";
                break;
            }

            case GL_OUT_OF_MEMORY :
            {
                Error = "GL_OUT_OF_MEMORY";
                Desc  = "there is not enough memory left to execute the command";
                break;
            }

            case GL_INVALID_FRAMEBUFFER_OPERATION_EXT :
            {
                Error = "GL_INVALID_FRAMEBUFFER_OPERATION_EXT";
                Desc  = "the object bound to FRAMEBUFFER_BINDING_EXT is not \"framebuffer complete\"";
                break;
            }
        }

        // Log the error
		MessageError("GLCheckError", "An internal OpenGL call failed in %s ( %d ) : %s, %s.", File, Line, Error, Desc);
    }
}

////////////////////////////////////////////////////////////
// Prints graphic device and OpenGL features
////////////////////////////////////////////////////////////
void DevicePrintFeatures()
{
	printf("Vendor:         %s\nRenderer: 	%s\nOpenGL Version: %s\nGLSL Version:	%s\nExtensions:	%s\n",
		DeviceInfoImpl.Features.Vendor, DeviceInfoImpl.Features.Renderer, DeviceInfoImpl.Features.Version,
			DeviceInfoImpl.Features.ShaderVersion, DeviceInfoImpl.Extensions);
}


////////////////////////////////////////////////////////////
// Access to Device Info structure
////////////////////////////////////////////////////////////
struct DeviceInfoType * DeviceGetInfo()
{
	return &DeviceInfoImpl;
}

////////////////////////////////////////////////////////////
/// Configure device states for rendering
////////////////////////////////////////////////////////////
bool DeviceInitialize()
{
	// Get library and device information
	DeviceInfoImpl.Features.Vendor			= (char*)glGetString(GL_VENDOR);
	DeviceInfoImpl.Features.Renderer		= (char*)glGetString(GL_RENDERER);
	DeviceInfoImpl.Features.Version			= (char*)glGetString(GL_VERSION);
	DeviceInfoImpl.Features.ShaderVersion	= (char*)glGetString(GL_SHADING_LANGUAGE_VERSION);

	{
		char * DevExt = (char*)glGetString(GL_EXTENSIONS);
		char * DevExtImpl = (char*)((PFNWGLGETEXTENSIONSSTRINGEXTPROC)DeviceGetExtension("wglGetExtensionsStringEXT"))();
		uint32 DevExtSize = strlen(DevExt);
		uint32 ExtStrSize = DevExtSize + strlen(DevExtImpl);
		DeviceInfoImpl.Extensions = MemoryAllocate(ExtStrSize + 1);

		strcpy(DeviceInfoImpl.Extensions, DevExt);
		strcpy(&DeviceInfoImpl.Extensions[DevExtSize], DevExtImpl);
		DeviceInfoImpl.Extensions[ExtStrSize - 1] = NULLCHAR;
	}


	if (!DeviceInfoImpl.Features.Vendor	|| !DeviceInfoImpl.Features.Renderer ||
		!DeviceInfoImpl.Features.Version || !DeviceInfoImpl.Features.ShaderVersion ||
		!DeviceInfoImpl.Extensions)
	{
		// Error
		return false;
	}

	// Get bits info
	glGetIntegerv(GL_RED_BITS,		&DeviceInfoImpl.Bits.Red);
    glGetIntegerv(GL_GREEN_BITS,	&DeviceInfoImpl.Bits.Green);
    glGetIntegerv(GL_BLUE_BITS,		&DeviceInfoImpl.Bits.Blue);
    glGetIntegerv(GL_ALPHA_BITS,	&DeviceInfoImpl.Bits.Alpha);
    glGetIntegerv(GL_DEPTH_BITS,	&DeviceInfoImpl.Bits.Depth);
	glGetIntegerv(GL_STENCIL_BITS,	&DeviceInfoImpl.Bits.Stencil);

    // Get max number of clipping planes
	glGetIntegerv(GL_MAX_CLIP_PLANES, &DeviceInfoImpl.Stack.ClipPlanes);

    // Get max modelview and projection matrix stacks
	glGetIntegerv(GL_MAX_MODELVIEW_STACK_DEPTH, &DeviceInfoImpl.Stack.ModelView);
	glGetIntegerv(GL_MAX_PROJECTION_STACK_DEPTH, &DeviceInfoImpl.Stack.Projection);
	glGetIntegerv(GL_MAX_ATTRIB_STACK_DEPTH, &DeviceInfoImpl.Stack.Attrib);

    // Get max texture stacks
	glGetIntegerv(GL_MAX_TEXTURE_STACK_DEPTH, &DeviceInfoImpl.Stack.Texture);

	// Get max number of lights, texture units, texture size and tessellation info
	glGetIntegerv(GL_MAX_LIGHTS, &DeviceInfoImpl.Limits.Lights);
	glGetIntegerv(GL_MAX_TEXTURES_UNITS_ARB, &DeviceInfoImpl.Limits.Units);
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &DeviceInfoImpl.Limits.Texture);
	glGetIntegerv(GL_MAX_TESS_GEN_LEVEL, &DeviceInfoImpl.Limits.Tessellation);
	glGetIntegerv(GL_MAX_PATCH_VERTICES, &DeviceInfoImpl.Limits.PatchVertices);

	// Shade model
	glShadeModel(GL_SMOOTH); // GL_FLAT

	// Set perspective calculations
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_FASTEST);

	// Print features
	#if COMPILE_TYPE == DEBUG_MODE
		DevicePrintFeatures();
	#endif

	// Load device extensions
	DeviceLoadExtensions();

	// Initialize states manager
	StatesManagerInitialize(&StatesManager);

	// Initialize matrix stack
	if (!MatrixRenderStack)
	{
		MatrixRenderStack = StackCreate(MATRIX_STACK_DEFAULT_SIZE);
	}

	return true;
}

////////////////////////////////////////////////////////////
/// Load the device extension pointers
////////////////////////////////////////////////////////////
void DeviceLoadExtensions()
{
	// Get supported extensions
	DeviceInfoImpl.Support.TextureNPOT		= DeviceCheckExtension("GL_ARB_texture_non_power_of_two");
	DeviceInfoImpl.Support.VBO				= DeviceCheckExtension("GL_ARB_vertex_buffer_object");
	DeviceInfoImpl.Support.EdgeClamp 		= DeviceCheckExtension("GL_EXT_texture_edge_clamp");
	DeviceInfoImpl.Support.TextureCombine	= DeviceCheckExtension("GL_ARB_texture_env_combine");
	DeviceInfoImpl.Support.CVA				= DeviceCheckExtension("GL_EXT_compiled_vertex_array");
	DeviceInfoImpl.Support.VARFence			= DeviceCheckExtension("GL_NV_vertex_array_range") && DeviceCheckExtension("GL_NV_Fence");
	DeviceInfoImpl.Support.PBuffer 			= DeviceCheckExtension("WGL_ARB_pixel_format") && DeviceCheckExtension("WGL_ARB_pbuffer");
	DeviceInfoImpl.Support.MakeCurrentRead	= DeviceCheckExtension("WGL_ARB_make_current_read");

	// Load library
#	if PLATFORM_TYPE == PLATFORM_WINDOWS_NT
		LibHandle = LoadLibraryA("opengl32.dll");
#	elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
		LibHandle = dlopen("libGL.so.1", RTLD_LAZY | RTLD_GLOBAL);
#	elif PLATFORM_TYPE == PLATFORM_MACOS
		LibHandle.BundleURL = CFURLCreateWithFileSystemPath(kCFAllocatorDefault,
								CFSTR("/System/Library/Frameworks/OpenGL.framework"),
								kCFURLPOSIXPathStyle, true);
		LibHandle.Bundle	  = CFBundleCreate(kCFAllocatorDefault, LibHandle.BundleURL);

		if (LibHandle == NULL)
			return false;
#	endif

	// Initialize extension pointers
	DeviceExtImpl.glLockArraysEXT = DeviceGetExtension("glLockArraysEXT");
	DeviceExtImpl.glUnlockArraysEXT = DeviceGetExtension("glUnlockArraysEXT");

	DeviceExtImpl.glMultiTexCoord2fARB = DeviceGetExtension("glMultiTexCoord2fARB");
	DeviceExtImpl.glActiveTextureARB = DeviceGetExtension("glActiveTextureARB");
	DeviceExtImpl.glClientActiveTextureARB = DeviceGetExtension("glClientActiveTextureARB");

	DeviceExtImpl.glGenBuffersARB  = DeviceGetExtension("glGenBuffersARB");
	DeviceExtImpl.glBindBufferARB  = DeviceGetExtension("glBindBufferARB");
	DeviceExtImpl.glBufferDataARB  = DeviceGetExtension("glBufferDataARB");
	DeviceExtImpl.glBufferSubDataARB  = DeviceGetExtension("glBufferSubDataARB");
	DeviceExtImpl.glDeleteBuffersARB  = DeviceGetExtension("glDeleteBuffersARB");
	DeviceExtImpl.glMapBufferARB  = DeviceGetExtension("glMapBufferARB");
	DeviceExtImpl.glUnmapBufferARB  = DeviceGetExtension("glUnmapBufferARB");
	DeviceExtImpl.glVertexAttribPointerARB  = DeviceGetExtension("glVertexAttribPointerARB");

	DeviceExtImpl.wglSwapIntervalEXT = DeviceGetExtension("wglSwapIntervalEXT");
	DeviceExtImpl.wglGetSwapIntervalEXT = DeviceGetExtension("wglGetSwapIntervalEXT");

	DeviceExtImpl.wglGetPixelFormatAttribivARB = DeviceGetExtension("wglGetPixelFormatAttribivARB");
	DeviceExtImpl.wglGetPixelFormatAttribfvARB = DeviceGetExtension("wglGetPixelFormatAttribfvARB");
	DeviceExtImpl.wglChoosePixelFormatARB = DeviceGetExtension("wglChoosePixelFormatARB");

	DeviceExtImpl.wglMakeContextCurrentARB = DeviceGetExtension("wglMakeContextCurrentARB");
	DeviceExtImpl.wglGetCurrentReadDCARB = DeviceGetExtension("wglGetCurrentReadDCARB");

	DeviceExtImpl.wglCreatePbufferARB = DeviceGetExtension("wglCreatePbufferARB");
	DeviceExtImpl.wglGetPbufferDCARB = DeviceGetExtension("wglGetPbufferDCARB");
	DeviceExtImpl.wglReleasePbufferDCARB = DeviceGetExtension("wglReleasePbufferDCARB");
	DeviceExtImpl.wglDestroyPbufferARB = DeviceGetExtension("wglDestroyPbufferARB");
	DeviceExtImpl.wglQueryPbufferARB = DeviceGetExtension("wglQueryPbufferARB");

	DeviceExtImpl.glFlushVertexArrayRangeNV = DeviceGetExtension("glFlushVertexArrayRangeNV");
	DeviceExtImpl.glVertexArrayRangeNV = DeviceGetExtension("glVertexArrayRangeNV");
	DeviceExtImpl.wglAllocateMemoryNV = DeviceGetExtension("wglAllocateMemoryNV");
	DeviceExtImpl.wglFreeMemoryNV = DeviceGetExtension("wglFreeMemoryNV");

	DeviceExtImpl.glDeleteFencesNV = DeviceGetExtension("glDeleteFencesNV");
	DeviceExtImpl.glGenFencesNV = DeviceGetExtension("glGenFencesNV");
	DeviceExtImpl.glIsFenceNV = DeviceGetExtension("glIsFenceNV");
	DeviceExtImpl.glTestFenceNV = DeviceGetExtension("glTestFenceNV");
	DeviceExtImpl.glGetFenceivNV = DeviceGetExtension("glGetFenceivNV");
	DeviceExtImpl.glFinishFenceNV = DeviceGetExtension("glFinishFenceNV");
	DeviceExtImpl.glSetFenceNV = DeviceGetExtension("glSetFenceNV");


	// Destroy library
#	if PLATFORM_TYPE == PLATFORM_WINDOWS_NT
		FreeLibrary(LibHandle);
#	elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
		dlclose(LibHandle);
#	elif PLATFORM_TYPE == PLATFORM_MACOS
		CFRelease(LibHandle.Bundle);
		CFRelease(LibHandle.BundleURL);
#	endif
}

////////////////////////////////////////////////////////////
/// Check the OpenGL extensions
////////////////////////////////////////////////////////////
bool DeviceCheckExtension(char * Extension)
{
	char * ExtensionsItr = &DeviceInfoImpl.Extensions[0];
	char * ExtensionsEnd = ExtensionsItr + strlen(ExtensionsItr);
	uint32 ExtensionLength = strlen(Extension);

	while (ExtensionsItr < ExtensionsEnd)
	{
		uint32 Length = strcspn(ExtensionsItr, " ");

		if ((ExtensionLength == Length) && (strncmp(Extension, ExtensionsItr, Length) == 0))
			return true;

		ExtensionsItr += (Length + 1);
	}

	return false;
}

////////////////////////////////////////////////////////////
/// Get the process address from an extension string
////////////////////////////////////////////////////////////
static void * DeviceGetExtension(char * Extension)
{
	void * Pointer = NULL;

#	if PLATFORM_TYPE == PLATFORM_WINDOWS_NT
		Pointer = wglGetProcAddress(Extension);
		if (!Pointer)
			Pointer = GetProcAddress(LibHandle, Extension);
#	elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
		Pointer = glXGetProcAddress((const GLubyte*)Extension);
		if (!Pointer)
			Pointer = dlsym(LibHandle, Extension);
#	elif PLATFORM_TYPE == PLATFORM_MACOS
		CFStringRef ExtString = CFStringCreateWithCString(kCFAllocatorDefault, Extension, kCFStringEncodingASCII);
		Pointer = CFBundleGetFunctionPointerForName(LibHandle.Bundle, ExtString);
		CFRelease(ExtString);
#	endif

	return Pointer;
}

////////////////////////////////////////////////////////////
/// Return extension OS specific pointer
////////////////////////////////////////////////////////////
struct DeviceExtType * DeviceExt()
{
	return &DeviceExtImpl;
}

void DeviceSetState(uint32 Mode)
{
	if (Mode & DEVICE_RENDERING_2D)
	{
		GLfloat Viewport[4];
		struct Matrix4f OrthoMatrix;

		// Set states
		StatesManagerSet(&StatesManager, STATES_LIGHTING_MODE,	STATES_LIGHTING_DISABLED);
		StatesManagerSet(&StatesManager, STATES_DEPTH_MODE,		STATES_DEPTH_DISABLED);
		StatesManagerSet(&StatesManager, STATES_DITHER_MODE,	STATES_DITHER_DISABLED);
		StatesManagerSet(&StatesManager, STATES_CULLFACE_MODE,	STATES_CULLFACE_DISABLED);
		StatesManagerSet(&StatesManager, STATES_LIGHTING_MODE,	STATES_LIGHTING_DISABLED);
		StatesManagerSet(&StatesManager, STATES_TEXTURING_MODE, STATES_TEXTURING_2D);
		StatesManagerSet(&StatesManager, STATES_POLYGON_MODE,	STATES_POLYGON_FILL);
		StatesManagerSet(&StatesManager, STATES_COLOR_MODE,		STATES_COLOR_ENABLED);

		// Set alpha
		if (Mode & DEVICE_RENDERING_ALPHA)
		{
			StatesManagerSet(&StatesManager, STATES_BLEND_MODE, STATES_BLEND_ALPHA);
		}
		else
		{
			StatesManagerSet(&StatesManager, STATES_BLEND_MODE, STATES_BLEND_NORMAL);
		}

		// Apply states
		StatesManagerApply(&StatesManager);

		// Get view port
		glGetFloatv(GL_VIEWPORT, Viewport);

		// Apply projection
		StackPush(MatrixRenderStack);

		// Calculate the projection	from viewport
		Matrix4fLoadOrtho(&OrthoMatrix, Viewport[0], Viewport[0] + Viewport[2], Viewport[1] + Viewport[3], Viewport[1], -1.0f, 1.0f);

		// Apply orthographic projection
		StackLoadMatrix(MatrixRenderStack, &OrthoMatrix);

		// Enable stack for model view
		StackPush(MatrixRenderStack);
	}
	else if (Mode & DEVICE_RENDERING_3D)
	{
		// Set states
		StatesManagerSet(&StatesManager, STATES_DEPTH_MODE,		STATES_DEPTH_ENABLED);
		StatesManagerSet(&StatesManager, STATES_DITHER_MODE,	STATES_DITHER_ENABLED);
		StatesManagerSet(&StatesManager, STATES_CULLFACE_MODE,	STATES_CULLFACE_ENABLED);
		StatesManagerSet(&StatesManager, STATES_LIGHTING_MODE,	STATES_LIGHTING_ENABLED);
		StatesManagerSet(&StatesManager, STATES_TEXTURING_MODE,	STATES_TEXTURING_2D); // STATES_TEXTURING_DISABLED
		StatesManagerSet(&StatesManager, STATES_POLYGON_MODE,	STATES_POLYGON_FILL); // STATES_POLYGON_WIREFRAME
		StatesManagerSet(&StatesManager, STATES_COLOR_MODE,		STATES_COLOR_ENABLED);

		// Set alpha (todo)
		if (Mode & DEVICE_RENDERING_ALPHA)
		{
			//glEnable(GL_DEPTH_ALPHA_TEST);
			//glAlphaFunc(GL_GREATER, 0.1f);
		}
		else
		{
			//glDisable(GL_DEPTH_ALPHA_TEST);
		}

		StatesManagerSet(&StatesManager, STATES_BLEND_MODE, STATES_BLEND_NORMAL);

		// Apply states
		StatesManagerApply(&StatesManager);
	}
}

void DeviceBegin()
{
	// Save OpenGL render states
	glPushAttrib(GL_ALL_ATTRIB_BITS);

	// Save current state
	StatesManagerSave(&StatesManager);

	// Apply projection to OpenGL
    glMatrixMode(GL_PROJECTION);
	glPushMatrix();

	glLoadMatrixf((GLfloat*)&StackGetMatrix(MatrixRenderStack)->v[0]);

	// Enable modelview to OpenGL
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();

	// Set identity by default
	glLoadIdentity();
}


void DeviceEnd()
{
	// Restore state
	StatesManagerRestore(&StatesManager);

	// Restore render states
	glPopAttrib();

	// Restore model view
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	// Restore projection
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
}
