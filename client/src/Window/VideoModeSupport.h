#ifndef WINDOW_VIDEOMODESUPPORT_H
#define WINDOW_VIDEOMODESUPPORT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

struct VideoMode
{
    uint32 Width;        ///< Video mode width, in pixels
    uint32 Height;       ///< Video mode height, in pixels
    uint32 BitsPerPixel; ///< Video mode pixel depth, in bits per pixels (32 by default)
};

struct VideoModeStruct
{
	uint32 Size;
	struct VideoMode * Modes;
};

struct VideoModeStruct VideoModeListDefault;

////////////////////////////////////////////////////////////
/// Get supported video modes
///
/// \param Modes : Array to fill with available video modes
///
////////////////////////////////////////////////////////////
#if PLATFORM_TYPE == PLATFORM_WINDOWS || defined(SYSTEM_MACOS)

	#include <windows.h>

    void VideoModeGetSupportedModes(struct VideoModeStruct * ModeList);

#elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_FREEBSD

    #include <X11/Xlib.h>
    #include <X11/extensions/Xrandr.h>

    void VideoModeGetSupportedModes(struct VideoModeStruct * ModeList, Display* Disp, int32 Screen, XIM * InputMethod);

#endif

////////////////////////////////////////////////////////////
/// Get current desktop video mode
///
/// \return Current desktop video mode
///
////////////////////////////////////////////////////////////
#if PLATFORM_TYPE == PLATFORM_WINDOWS || defined(SYSTEM_MACOS)

    void VideoModeGetDesktopMode(struct VideoMode * Mode);

#elif PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_FREEBSD

    void VideoModeGetDesktopMode(struct VideoMode * Mode, Display* Disp, int * Screen, XIM * InputMethod);

#endif

////////////////////////////////////////////////////////////
/// Open the display (if not already done) (X11 Impl)
///
/// \return True if the display is properly opened
///
////////////////////////////////////////////////////////////
#if PLATFORM_TYPE == PLATFORM_LINUX || PLATFORM_TYPE == PLATFORM_FREEBSD

	bool OpenDisplay(Display* Disp, int32 * Screen, XIM * InputMethod);

#endif

#endif // WINDOW_VIDEOMODESUPPORT_H
