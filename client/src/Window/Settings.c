////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Window/Settings.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

int32 SettingsEvaluateConfig(struct VideoMode * Mode, struct WindowSettings * Settings,
							 int32 ColorBits, int32 DepthBits, int32 StencilBits, int32 Antialiasing)
{
    return abs((int32)(Mode->BitsPerPixel          - ColorBits))   +
           abs((int32)(Settings->DepthBits         - DepthBits))   +
           abs((int32)(Settings->StencilBits       - StencilBits)) +
           abs((int32)(Settings->AntialiasingLevel - Antialiasing));
}
