////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Display.h>
#include <Graphics/Font.h>
#include <System/Timer.h>

#if COMPILE_TYPE == DEBUG_MODE
//#include <Scene/Terrain.h>
#endif

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Timer TimerData;		///< Timer
uint32 FrameCounter = 0;	///< Frames per second counter
char   FrameText[32];		///< Char pointer to fps text

#if COMPILE_TYPE == DEBUG_MODE
//extern char CameraText[0xFF];
#endif

////////////////////////////////////////////////////////////
/// Initialize user display info
////////////////////////////////////////////////////////////
void DisplayInitialize()
{
	// Reset timer
	TimerReset(&TimerData);
}

////////////////////////////////////////////////////////////
/// Render user display info
////////////////////////////////////////////////////////////
void DisplayUpdate()
{
	float ElapsedTime = TimerGetTime(&TimerData);

	// Update
	FrameCounter++;

	if (ElapsedTime > 300.0f)
	{
		// Format string
		sprintf(FrameText, "FPS: %f", (float)(FrameCounter * 1000.0f) / ElapsedTime );

		// Reset frame counter
		FrameCounter = 0;

		// Restart timer
		TimerReset(&TimerData);
	}

	// Render
	FontRenderText(5, 5, FrameText);
}
