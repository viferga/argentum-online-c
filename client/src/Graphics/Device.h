#ifndef GRAPHICS_DEVICE_H
#define GRAPHICS_DEVICE_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>
#include <Platform.h>
#include <Window/VideoModeSupport.h>
#include <Window/Settings.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define PIPELINE_SYSTEM_FIXED			0x00
#define PIPELINE_SYSTEM_PROGRAMMABLE	0x01

#define RENDER_SYSTEM_GL				(0x01 << 0x00)
#define RENDER_SYSTEM_GL2				(0x01 << 0x01)
#define RENDER_SYSTEM_GL3				(0x01 << 0x02)
#define RENDER_SYSTEM_GL4				(0x01 << 0x03)
#define RENDER_SYSTEM_GLES1				(0x01 << 0x04)
#define RENDER_SYSTEM_GLES2				(0x01 << 0x05)
#define RENDER_SYSTEM_DX9				(0x01 << 0x06)
#define RENDER_SYSTEM_DX10				(0x01 << 0x07)
#define RENDER_SYSTEM_DX11				(0x01 << 0x08)

#define SHADER_SYSTEM_GLSL				(0x01 << 0x00)
#define SHADER_SYSTEM_CG				(0x01 << 0x01)
#define SHADER_SYSTEM_CUDA				(0x01 << 0x02)
#define SHADER_SYSTEM_DX				(0x01 << 0x03)

#if PLATFORM_TYPE == PLATFORM_WINDOWS
#	define RENDER_SYSTEM_TYPE RENDER_SYSTEM_GL
#	include <windows.h>

#	include <GL/gl.h>

#	ifndef WGL_WGLEXT_PROTOTYPES
#		define WGL_WGLEXT_PROTOTYPES
#	endif
#	include <GL/wglext.h>

#	ifndef GL_GLEXT_PROTOTYPES
#		define GL_GLEXT_PROTOTYPES
#	endif
#	include <GL/glext.h>
#elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_BSD
#	define RENDER_SYSTEM_TYPE RENDER_SYSTEM_GL
#	include <GL/gl.h>
#	include <GL/glu.h>

#	ifndef GLX_GLXEXT_PROTOTYPES
#		define GLX_GLXEXT_PROTOTYPES
#	endif
#	include <GL/glxext.h>

#	ifndef GL_GLEXT_PROTOTYPES
#		define GL_GLEXT_PROTOTYPES
#	endif
#	include <GL/glext.h>
#elif PLATFORM_TYPE == PLATFORM_MACOS
#	define RENDER_SYSTEM_TYPE RENDER_SYSTEM_GL
#	include <OpenGL/gl.h>

#	ifndef GL_GLEXT_PROTOTYPES
#		define GL_GLEXT_PROTOTYPES
#	endif
#	include <OpenGL/glext.h>
#elif PLATFORM_TYPE == PLATFORM_ANDROID
#	define RENDER_SYSTEM_TYPE RENDER_SYSTEM_GLES2
#	include <GLES2/gl2.h>
#	include <GLES2/gl2ext.h>
#elif PLATFORM_TYPE == PLATFORM_IOS
#	define RENDER_SYSTEM_TYPE RENDER_SYSTEM_GLES2
#	include <OpenGLES/ES2/gl.h>
#	include <OpenGLES/ES2/glext.h>	
#elif PLATFORM_TYPE == PLATFORM_NACL
#	define RENDER_SYSTEM_TYPE RENDER_SYSTEM_GLES2
#	include <ppapi/gles2/gl2ext_ppapi.h>
#	include <ppapi/c/ppb_opengles.h>

#	include <GLES2/gl2.h>
#	include <GLES2/gl2ext.h>
//	Not implemented (doc: https://github.com/rlane/nacl-gl-sample/blob/master/nacl-gl-sample.c)
#endif

#if RENDER_SYSTEM_TYPE == RENDER_SYSTEM_GLES2 || (PLATFORM_TYPE != PLATFORM_IOS && PLATFORM_TYPE != PLATFORM_ANDROID)
#	define RENDER_PIPELINE_TYPE	RENDER_PIPELINE_PROGRAMMABLE
#else
#	define RENDER_PIPELINE_TYPE	RENDER_PIPELINE_FIXED
#endif

#if RENDER_PIPELINE_TYPE == RENDER_PIPELINE_PROGRAMMABLE
#	if (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_GL)
#		undef  RENDER_SYSTEM_TYPE
#		define RENDER_SYSTEM_TYPE (RENDER_SYSTEM_GL | RENDER_SYSTEM_GL2) //< By default
#	endif
#endif

#if (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_GL)
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
#		include <Graphics/Win32/DeviceGLImpl.h>
#	elif PLATFORM_TYPE == PLATFORM_LINUX
#		include <Graphics/Linux/DeviceGLImpl.h>
#	elif PLATFORM_TYPE == PLATFORM_MACOS
#		include <Grahpics/Macos/DeviceGLImpl.h>
#	endif
#elif (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_GL2)
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
#		include <Graphics/Win32/DeviceGL2Impl.h>
#	elif PLATFORM_TYPE == PLATFORM_LINUX
#		include <Graphics/Linux/DeviceGL2Impl.h>
#	elif PLATFORM_TYPE == PLATFORM_MACOS
#		include <Grahpics/Macos/DeviceGL2Impl.h>
#	endif
#elif (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_GL3)
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
#		include <Graphics/Win32/DeviceGL3Impl.h>
#	elif PLATFORM_TYPE == PLATFORM_LINUX
#		include <Graphics/Linux/DeviceGL3Impl.h>
#	elif PLATFORM_TYPE == PLATFORM_MACOS
#		include <Grahpics/Macos/DeviceGL3Impl.h>
#	endif
#	ifndef __gl_h_
#		define __gl_h_
#	endif
#elif (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_GL4)
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
#		include <Graphics/Win32/DeviceGL4Impl.h>
#	elif PLATFORM_TYPE == PLATFORM_LINUX
#		include <Graphics/Linux/DeviceGL4Impl.h>
#	elif PLATFORM_TYPE == PLATFORM_MACOS
#		include <Grahpics/Macos/DeviceGL4Impl.h>
#	endif
#elif (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_DX9)
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
#		include <Graphics/Win32/DeviceDX9Impl.h>
#	endif
#elif (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_DX10)
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
#		include <Graphics/Win32/DeviceDX10Impl.h>
#	endif
#elif (RENDER_SYSTEM_TYPE & RENDER_SYSTEM_DX11)
#	if PLATFORM_TYPE == PLATFORM_WINDOWS
#		include <Graphics/Win32/DeviceDX11Impl.h>
#	endif
#endif

#if PLATFORM_TYPE == PLATFORM_WINDOWS
	typedef HDC WndContext;
#elif PLATFORM_TYPE == PLATFORM_LINUX

#elif PLATFORM_TYPE == PLATFORM_MACOS

#else
	typedef void* DeviceContext;
#endif

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct DeviceInfoType
{
	struct FeaturesInfo				///< API Features
	{
		char * Vendor;
		char * Renderer;
		char * Version;
		char * ShaderVersion;
	} Features;

	struct BitsInfo					///< Bits info
	{
		int32 Red;
		int32 Green;
		int32 Blue;
		int32 Alpha;
		int32 Depth;
		int32 Stencil;
	} Bits;

	struct StackInfo				///< Sizes of memory stack
	{
		int32 Attrib;
		int32 ModelView;
		int32 Projection;
		int32 ClipPlanes;
		int32 Texture;
	} Stack;

	struct LimitsInfo
	{
		int32 Lights;				///< Lights max size
		int32 Units;				///< Multitexture units
		int32 Texture;				///< Texture max size
		int32 Tessellation;			///< Tessellation - max level size
		int32 PatchVertices;		///< Tessellation - max vertices per patch
	} Limits;

	struct ExtensionSupport
	{
		bool TextureNPOT;		    ///< Texture not power of two
		bool VBO;					///< Vertex buffer objects
		bool CVA;				    ///< Compiled vertex arrays
		bool EdgeClamp;			    ///< Edge clapmp
		bool PBuffer;			    ///< Pixel buffer
		bool MakeCurrentRead;	    ///< ARB Make current read
		bool VARFence;			    ///< Vertex array range
		bool TextureCombine;	    ///< Texture NV Combine
		bool MultiSample;
	} Support;

	char * Extensions;				///< Extension string
};

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Initialize current device (loads extensions and context)
///
////////////////////////////////////////////////////////////
void DeviceCreate(WndContext Target, struct VideoMode * Mode, struct WindowSettings * Params);

////////////////////////////////////////////////////////////
/// Destroy current device (delete extensions and context)
///
////////////////////////////////////////////////////////////
void DeviceDestroy();

////////////////////////////////////////////////////////////
/// Reset current device
///
////////////////////////////////////////////////////////////
void DeviceReset();

////////////////////////////////////////////////////////////
/// Clear current device
///
////////////////////////////////////////////////////////////
void DeviceClear();

////////////////////////////////////////////////////////////
/// Check if the current context is created
///
////////////////////////////////////////////////////////////
bool DeviceContextValid();

////////////////////////////////////////////////////////////
/// Check if there's an active context on the current thread
///
////////////////////////////////////////////////////////////
bool DeviceContextActive();

////////////////////////////////////////////////////////////
/// Enable / disable vertical synchronization
///
/// \param Enabled : True to enable v-sync, false to deactivate
///
////////////////////////////////////////////////////////////
void DeviceUseVerticalSync(bool Enabled);

////////////////////////////////////////////////////////////
/// Set the render context associated to window context
///
/// \param Target : Pointer to the render target
///
////////////////////////////////////////////////////////////
void DeviceSetRenderTarget(WndContext Target);

////////////////////////////////////////////////////////////
// Access to Device Info structure
////////////////////////////////////////////////////////////
struct DeviceInfoType * DeviceGetInfo();

////////////////////////////////////////////////////////////
/// Check the last device error
////////////////////////////////////////////////////////////
void DeviceCheckError(char * File, uint32 Line);

////////////////////////////////////////////////////////////
/// Macro to check every Device API call
////////////////////////////////////////////////////////////
#if COMPILE_TYPE == DEBUG_MODE
//	In debug mode, perform a test on every call
#	define DeviceCheck(Func) ((Func), DeviceCheckError(__FILE__, __LINE__))
#else
//	Else, we don't add any overhead
#	define DeviceCheck(Func) (Func)
#endif

////////////////////////////////////////////////////////////
// Prints graphic device and API features
////////////////////////////////////////////////////////////
void DevicePrintFeatures();

////////////////////////////////////////////////////////////
/// Load the API extension pointers
///
////////////////////////////////////////////////////////////
void DeviceLoadExtensions();

////////////////////////////////////////////////////////////
/// Check the API extensions
///
////////////////////////////////////////////////////////////
bool DeviceCheckExtension(char * Extension);

////////////////////////////////////////////////////////////
/// Get the process address from an extension string
///
////////////////////////////////////////////////////////////
void * DeviceGetExtension(char * Extension);

////////////////////////////////////////////////////////////
/// Return binding constant associated to the texture target
///
////////////////////////////////////////////////////////////
uint32 DeviceBindingConst(uint32 Target);

#endif // GRAPHICS_DEVICE_H
