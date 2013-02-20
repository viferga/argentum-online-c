////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Graphics/Device.h>
#include <System/Error.h>
#include <System/IOHelper.h>

/**
 * ONLY FOR TEST!
 */

/*
uint32  RenderingStates[GL_STATES_COUNT];


////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#if PLATFORM_TYPE == PLATFORM_WINDOWS
#	include <windows.h>
	typedef HMODULE glLibraryHandle;
#elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
#	include <dlfcn.h>
#	include <GL/glx.h>
	typedef void* glLibraryHandle;
#elif PLATFORM_TYPE == PLATFORM_MACOS
#	include <Carbon/Carbon.h>
	typedef struct {
		CFBundleRef Bundle;
		CFURLRef	BundleURL;
	} glLibraryHandle;
#else
	typedef int8 glLibraryHandle;
#endif

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
static struct glInfoType		glInfo;
static		  glLibraryHandle	glLibHandle;

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Configure OpenGL states for rendering
////////////////////////////////////////////////////////////
bool glCreate()
{
	// Get library and device information
	glInfo.Vendor		= (char*)glGetString(GL_VENDOR);
	glInfo.Renderer		= (char*)glGetString(GL_RENDERER);
	glInfo.Version		= (char*)glGetString(GL_VERSION);
	glInfo.Pipeline		= (char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
	glInfo.Extensions	= (char*)glGetString(GL_EXTENSIONS);

	if (!glInfo.Vendor	|| !glInfo.Renderer ||
		!glInfo.Version || !glInfo.Pipeline || !glInfo.Extensions)
	{
		// Error
		return false;
	}

	// Get bits info
	glGetIntegerv(GL_RED_BITS,		&glInfo.Bits.Red);
    glGetIntegerv(GL_GREEN_BITS,	&glInfo.Bits.Green);
    glGetIntegerv(GL_BLUE_BITS,		&glInfo.Bits.Blue);
    glGetIntegerv(GL_ALPHA_BITS,	&glInfo.Bits.Alpha);
    glGetIntegerv(GL_DEPTH_BITS,	&glInfo.Bits.Depth);
	glGetIntegerv(GL_STENCIL_BITS,	&glInfo.Bits.Stencil);

    // Get max number of clipping planes
	glGetIntegerv(GL_MAX_CLIP_PLANES, &glInfo.Stack.ClipPlanes);

    // Get max modelview and projection matrix stacks
	glGetIntegerv(GL_MAX_MODELVIEW_STACK_DEPTH, &glInfo.Stack.ModelView);
	glGetIntegerv(GL_MAX_PROJECTION_STACK_DEPTH, &glInfo.Stack.Projection);
	glGetIntegerv(GL_MAX_ATTRIB_STACK_DEPTH, &glInfo.Stack.Attrib);

    // Get max texture stacks
	glGetIntegerv(GL_MAX_TEXTURE_STACK_DEPTH, &glInfo.Stack.Texture);

	// Get max number of lights, texture units, texture size and tessellation info
	glGetIntegerv(GL_MAX_LIGHTS, &glInfo.Limits.Lights);
	glGetIntegerv(GL_MAX_TEXTURES_UNITS_ARB, &glInfo.Limits.Units);
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &glInfo.Limits.Texture);
	glGetIntegerv(GL_MAX_TESS_GEN_LEVEL, &glInfo.Limits.Tessellation);
	glGetIntegerv(GL_MAX_PATCH_VERTICES, &glInfo.Limits.PatchVertices);
	
	// Shade model
	glShadeModel(GL_SMOOTH); // GL_FLAT

	// Set perspective calculations
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_FASTEST);

	// Print features
	#if COMPILE_TYPE == DEBUG_MODE
		glPrintFeatures();
	#endif

	// Load OpenGL extensions
	glLoadExtensions();

	return true;
}

////////////////////////////////////////////////////////////
/// Destroys OpenGL API
////////////////////////////////////////////////////////////
void glDestroy()
{

}

////////////////////////////////////////////////////////////
/// Check the last OpenGL error
////////////////////////////////////////////////////////////
void glCheckError(char * File, uint32 Line)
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
/// Load the OpenGL extension pointers
////////////////////////////////////////////////////////////
void glLoadExtensions()
{
	// Get supported extensions
	glInfo.Support.TextureNPOT		= glCheckExtension("GL_ARB_texture_non_power_of_two");
	glInfo.Support.VBO				= glCheckExtension("GL_ARB_vertex_buffer_object");
	glInfo.Support.EdgeClamp 		= glCheckExtension("GL_EXT_texture_edge_clamp");
	glInfo.Support.TextureCombine	= glCheckExtension("GL_ARB_texture_env_combine");
	glInfo.Support.CVA				= glCheckExtension("GL_EXT_compiled_vertex_array");
	glInfo.Support.VARFence			= glCheckExtension("GL_NV_vertex_array_range") && glCheckExtension("GL_NV_Fence");
	glInfo.Support.PBuffer 			= glCheckExtension("WGL_ARB_pixel_format") && glCheckExtension("WGL_ARB_pbuffer");
	glInfo.Support.MakeCurrentRead	= glCheckExtension("WGL_ARB_make_current_read");

	// Load library
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
		glLibHandle = LoadLibraryA("opengl32.dll");
#	elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
		glLibHandle = dlopen("libGL.so.1", RTLD_LAZY | RTLD_GLOBAL);
#	elif PLATFORM_TYPE == PLATFORM_MACOS
		glLibHandle.BundleURL = CFURLCreateWithFileSystemPath(kCFAllocatorDefault,
								CFSTR("/System/Library/Frameworks/OpenGL.framework"),
								kCFURLPOSIXPathStyle, true);
		glLibHandle.Bundle	  = CFBundleCreate(kCFAllocatorDefault, glLibHandle.BundleURL);

		if (glLibHandle == NULL)
			return false;
#	endif

	// Initialize extension pointers
	// ...

	// Destroy library
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
		FreeLibrary(glLibHandle);
#	elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
		dlclose(glLibHandle);
#	elif PLATFORM_TYPE == PLATFORM_MACOS
		CFRelease(glLibHandle.Bundle);
		CFRelease(glLibHandle.BundleURL);
#	endif
}

////////////////////////////////////////////////////////////
/// Check the OpenGL extensions
////////////////////////////////////////////////////////////
bool glCheckExtension(char * Extension)
{
	char * ExtensionsItr = &glInfo.Extensions[0];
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
static void * glGetExtension(char * Extension)
{
	void * Pointer = NULL;

#	if PLATFORM_TYPE == PLATFORM_WINDOWS
		Pointer = wglGetProcAddress(Extension);
		if (!Pointer)
			Pointer = GetProcAddress(glLibHandle, Extension);
#	elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
		Pointer = glXGetProcAddress((const GLubyte*)Extension);
		if (!Pointer)
			Pointer = dlsym(glLibHandle, Extension);
#	elif PLATFORM_TYPE == PLATFORM_MACOS
		CFStringRef ExtString = CFStringCreateWithCString(kCFAllocatorDefault, Extension, kCFStringEncodingASCII);
		Pointer = CFBundleGetFunctionPointerForName(glLibHandle.Bundle, ExtString);
		CFRelease(ExtString);
#	endif

	return Pointer;
}

////////////////////////////////////////////////////////////
// Prints graphic device and OpenGL features
////////////////////////////////////////////////////////////
void glPrintFeatures()
{
	printf("Vendor:         %s\nRenderer: 	%s\nOpenGL Version: %s\nGLSL Version:	%s\nExtensions:	%s\n",
			glInfo.Vendor,  glInfo.Renderer, glInfo.Version,	glInfo.Pipeline,	glInfo.Extensions);
}

////////////////////////////////////////////////////////////
// Access to OpenGL Info structure
////////////////////////////////////////////////////////////
struct glInfoType * glGetInfo()
{
	return &glInfo;
}

////////////////////////////////////////////////////////////
// Return binding constant associated to the texture target
////////////////////////////////////////////////////////////
uint32 glBindingConst(uint32 Target)
{
	switch (Target)
	{
		case GL_TEXTURE_1D :
			return GL_TEXTURE_BINDING_1D;

		case GL_TEXTURE_2D :
			return GL_TEXTURE_BINDING_2D;

		case GL_TEXTURE_3D :
			return GL_TEXTURE_BINDING_3D;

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
	}

	return 0;
}


// ONLY FOR TEST!

////////////////////////////////////////////////////////////
/// Clear OpenGL scene
////////////////////////////////////////////////////////////
void OpenGLClear()
{
        // Reset the current viewport
        glViewport(0, 0, 1024, 768);

        // Clear Screen And Depth Buffer
//      if (GL_HELPER_CLEAR_DEPTH)
//        {
//                if (GL_HELPER_RENDER_2D)
//                {
//                        if (DepthEvenFlag)
//                        {
//                                glDepthFunc( GL_LESS );
//                                glDepthRange( 0.0, 0.5 );
//                        }
//                        else
//                        {
//                                glDepthFunc( GL_GREATER );
//                                glDepthRange( 1.0, 0.5 );
//                        }
//
//                        DepthEvenFlag = !DepthEvenFlag;
//                }
//
//                glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
//        }
//        else
//        {
//                glClear( GL_COLOR_BUFFER_BIT );
//        }

        glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
}

////////////////////////////////////////////////////////////
/// Set rendering states
////////////////////////////////////////////////////////////
void OpenGLSetState(uint32 State, uint32 Value)
{
        RenderingStates[State] = Value;
}

////////////////////////////////////////////////////////////
/// Begin rendering states
////////////////////////////////////////////////////////////
void OpenGLBegin()
{
        if (RenderingStates[GL_STATES_MODE] == GL_STATES_SAVE)
        {
                // Save render states
                glPushAttrib(GL_ALL_ATTRIB_BITS);

                // Save matrices
                glMatrixMode(GL_MODELVIEW);
                glPushMatrix();
                glMatrixMode(GL_PROJECTION);
                glPushMatrix();
        }

        if (RenderingStates[GL_POLYGON_TYPE] == GL_POLYGON_WIREFRAME)
        {
                // Set the width of the lines
                glLineWidth(1.0f);

                // Polygon mode
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        }
        else if (RenderingStates[GL_POLYGON_TYPE] == GL_POLYGON_FILL)
        {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }

        if (RenderingStates[GL_RENDERING_MODE] == GL_RENDERING_2D)
        {
                GLint Viewport[4];

                glGetIntegerv(GL_VIEWPORT, Viewport);

        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();

                glOrtho(Viewport[0], Viewport[0] + Viewport[2], Viewport[1] + Viewport[3], Viewport[1], -1.0f, 1.0f);

                glMatrixMode(GL_MODELVIEW);
                glPushMatrix();
                glLoadIdentity();

        glPushAttrib(GL_DEPTH_BUFFER_BIT | GL_LIGHTING_BIT);

        glDisable(GL_DEPTH_TEST);
        glDisable(GL_LIGHTING);
                glDisable(GL_DITHER);

                glEnable(GL_TEXTURE_2D);

                if (RenderingStates[GL_ALPHA_MODE] == GL_ALPHA_DISABLED)
                {
                        glBlendFunc(GL_ONE,GL_ZERO);
                        glDisable(GL_BLEND);
                }
                else if (RenderingStates[GL_ALPHA_MODE] == GL_ALPHA_ENABLED)
                {
                        glEnable(GL_BLEND);
                        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                        glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
                        glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
                }
        }
        else if (RenderingStates[GL_RENDERING_MODE] == GL_RENDERING_3D)
        {
                glEnable(GL_DEPTH_TEST);
                glDepthFunc(GL_LEQUAL);

                glEnable(GL_LIGHTING);
                glEnable(GL_DITHER);
                glEnable(GL_CULL_FACE);

                glDisable(GL_TEXTURE_2D);

                if (RenderingStates[GL_ALPHA_MODE] == GL_ALPHA_DISABLED)
                {
                        //glDisable(GL_DEPTH_ALPHA_TEST);
                }
                else if (RenderingStates[GL_ALPHA_MODE] == GL_ALPHA_ENABLED)
                {
                        //glEnable(GL_DEPTH_ALPHA_TEST);
                        //glAlphaFunc(GL_GREATER, 0.1f);
                }
        }

        if (RenderingStates[GL_COLOR_MODE] == GL_COLOR_ENABLE)
        {
                glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
                glEnable(GL_COLOR_MATERIAL);
        }
}

////////////////////////////////////////////////////////////
/// End rendering states
////////////////////////////////////////////////////////////
void OpenGLEnd()
{
        if (RenderingStates[GL_STATES_MODE] == GL_STATES_SAVE)
        {
                // Restore render states
                glPopAttrib();

                // Restore matrices
                glMatrixMode(GL_PROJECTION);
                glPopMatrix();
                glMatrixMode(GL_MODELVIEW);
                glPopMatrix();
        }

        if (RenderingStates[GL_RENDERING_MODE] == GL_RENDERING_2D)
        {
        glPopAttrib();

                glMatrixMode(GL_PROJECTION);
                glPopMatrix();

                glMatrixMode(GL_MODELVIEW);
                glPopMatrix();

                glDisable(GL_BLEND);
                glDisable(GL_TEXTURE_2D);

                glEnable(GL_DEPTH_TEST);
        glEnable(GL_LIGHTING);
                glEnable(GL_DITHER);
        }
        else if (RenderingStates[GL_RENDERING_MODE] == GL_RENDERING_3D)
        {
                glDisable(GL_DEPTH_TEST);
                glDisable(GL_LIGHTING);
                glDisable(GL_DITHER);
                glDisable(GL_CULL_FACE);
                
                glEnable(GL_TEXTURE_2D);

                if (RenderingStates[GL_ALPHA_MODE] == GL_ALPHA_ENABLED)
                {
                        //glDisable(GL_DEPTH_ALPHA_TEST);
                }
        }

        if (RenderingStates[GL_COLOR_MODE] == GL_COLOR_ENABLE)
        {
                glDisable(GL_COLOR_MATERIAL);
        }
}
*/
