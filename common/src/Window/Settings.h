#ifndef WINDOW_SETTINGS_H
#define WINDOW_SETTINGS_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Window/VideoModeSupport.h>

////////////////////////////////////////////////////////////
/// Structure defining the creation settings of window
////////////////////////////////////////////////////////////
struct WindowSettings
{
    uint32 DepthBits;         ///< Bits of the depth buffer		(24 by default)
    uint32 StencilBits;       ///< Bits of the stencil buffer	(8  by default)
    uint32 AntialiasingLevel; ///< Level of antialiasing		(0  by default)
};

////////////////////////////////////////////////////////////
/// Evaluate a pixel format configuration.
/// This functions can be used by implementations that have
/// several valid formats and want to get the best one
////////////////////////////////////////////////////////////
int32 SettingsEvaluateConfig(struct VideoMode * Mode, struct WindowSettings * Settings,
							 int32 ColorBits, int32 DepthBits, int32 StencilBits, int32 Antialiasing);

#endif // WINDOW_SETTINGS_H
