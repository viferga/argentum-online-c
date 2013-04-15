////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Application.h>

#include <Network/Protocol.h>		///< Network includes (must be first because of Win32)

#include <System/Platform.h>		///< Platform SO includes
#include <System/Thread.h>
#include <System/Mutex.h>
#include <System/CPUInfo.h>

#include <Math/General.h>

#include <Window/Window.h>			///< Window includes

#include <Graphics/Device.h> 		///< Graphic includes
#include <Graphics/StatesManager.h>
#include <Graphics/Font.h>
#include <Graphics/Texture.h>
#include <Graphics/TextureManager.h>
#include <Graphics/VideoRender.h>

#include <Audio/OpenALHelper.h> 	///< Audio includes
#include <Audio/SoundManager.h>

#include <Game/Configuration.h>		///< Game includes
#include <Game/Language.h>
#include <Game/Intro.h>
#include <Game/Login.h>
#include <Game/Index.h>
#include <Game/Display.h>
#include <Game/User.h>

#include <Gui/WindowManager.h>		///< GUI includes

#include <Scene/SceneManager.h>		///< Scene includes
#include <Scene/Entity.h>

struct SceneType * Scene;
struct Timer AppTimer;

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
uint32	GameStatus		= GAME_DESTROY;	///< Game status controller
Mutex   GameStatusMutex;                ///< Game status mutex
Thread  GameEventsThread;               ///< Game event update thread

struct StatesStack RenderStates;

////////////////////////////////////////////////////////////
/// Initialize the application
////////////////////////////////////////////////////////////
bool GameInitialize()
{
	struct VideoMode		DefaultMode;
	struct WindowSettings	Settings;

	TimerReset(&AppTimer);

	// Initialize math library
	MathInitialize();

	// Initialize the game status mutex
	MutexInitialize(&GameStatusMutex);

	// Set status of the game
	GameSetStatus(GAME_INITIALIZE);

	// Initialize the configuration
	ConfigInitialize();

	// Platform Initialize
	#if PLATFORM_TYPE == PLATFORM_MACOS
		InitializeWorkingDirectory(); // Specific in MacOS
	#endif

	// Get the CPU features
	CPUInitialize();

	// Create the window handle
	DefaultMode.Width = 1024;
	DefaultMode.Height = 768;
	DefaultMode.BitsPerPixel = ConfigGet()->BitsPerPixel;

	Settings.DepthBits = 24;
	Settings.StencilBits = 8;
	Settings.AntialiasingLevel = 0;

	if (!WindowCreate(&DefaultMode,
					  APPLICATION_NAME,
					  #if COMPILE_TYPE == DEBUG_MODE
						NonStyle,
					  #else
						ConfigGet()->WindowStyle,
					  #endif
					  &Settings))
        return false;

	// Set the processor affinity
	#if COMPILE_TYPE == DEBUG_MODE
		SystemSetProcessorAffinity();
    #endif

	#if COMPILE_TYPE == DEBUG_MODE
        WindowShowMouseCursor(true);
    #else
        WindowShowMouseCursor(false);
    #endif

	DeviceUseVerticalSync(ConfigGet()->Vsync);

	// Initialize Fonts
	FontInitialize();

	// Initialize scene
	if (!(Scene = SceneManagerCreate()))
		return false;

	// Initialize Audio Device
	AudioInitializeDevice();

	if (!IndexInitialize())
		return false;

	// Initialize language
	if (!LanguageInitialize())
		return false;

	// Initialize the display
	DisplayInitialize();

	// Initialize the protocol
	ProtocolInitialize();

	// Initialize the gui
	GuiInitialize();

	// Show intro
	#if COMPILE_TYPE == RELEASE_MODE
		DeviceSetState(DEVICE_RENDERING_MODE, DEVICE_RENDERING_2D);

		DeviceBegin();
			IntroShow();
		DeviceEnd();
	#endif

	// Set status to login
	// GameSetStatus(GAME_LOGIN);
	GameSetStatus(GAME_RUN);

	StatesManagerInitialize(&RenderStates);

    // Launch the event thread
    ThreadLaunch(&GameEventsThread, (FuncType)&GameEvents, NULL);

	return true;
}

////////////////////////////////////////////////////////////
/// Update the events of the application
////////////////////////////////////////////////////////////
void GameEvents()
{
    uint32 StatusController = GAME_DESTROY;

	do
    {
		struct Event Evt = {{0}};

        // Get the event
        WindowGetEvent(&Evt);

        // Get the game status
        GameGetStatus(&StatusController);

        // Update game status events
		switch (StatusController)
		{
			case GAME_LOGIN :
				if (Evt.Key.Code == Esc)
					GameSetStatus(GAME_DESTROY);
				if (Evt.Key.Code == R)
					GameSetStatus(GAME_RUN);
				break;

			case GAME_ACCOUNT :
				if (Evt.Key.Code == Esc)
					GameSetStatus(GAME_LOGIN);
				break;

			case GAME_RUN :
			{
				float ElapsedTime = TimerGetTime(&AppTimer);

				if (Evt.Key.Code == Q)
				{
					// GameSetStatus(GAME_ACCOUNT);
					GameSetStatus(GAME_DESTROY);
				}

				if (ElapsedTime > 16.6f)
				{
					SceneManagerUpdate(Scene, ElapsedTime * 0.0018f);
					TimerReset(&AppTimer);
				}

				if (Evt.Key.Code == F1)
					TextureScreenShot(WindowWidth, WindowHeight);

				break;
			}
		}

        // Compute the user interface
        GuiUpdate(&Evt);

		#if COMPILE_TYPE == DEBUG_MODE
		//	SystemSleep(5);
		#endif
    } while (StatusController != GAME_DESTROY);
}

////////////////////////////////////////////////////////////
/// Run the application
////////////////////////////////////////////////////////////
void GameRun()
{
    uint32 StatusController = GAME_DESTROY;

	do
	{
		// Clear device scene
		DeviceClear(true, false);

		// Reset the current modelview matrix
		glLoadIdentity();

		// Get the game status
		GameGetStatus(&StatusController);

		// Check keys
		switch (StatusController)
		{
			case GAME_LOGIN :
//				DeviceSetState(DEVICE_RENDERING_MODE, DEVICE_RENDERING_2D);

//				DeviceBegin();
					LoginRenderLogo();
//				DeviceEnd();
				break;

			case GAME_ACCOUNT :
//				DeviceSetState(DEVICE_RENDERING_MODE, DEVICE_RENDERING_2D);

//				DeviceBegin();
					LoginRenderLogo();
//				DeviceEnd();
				break;

			case GAME_RUN :
//				DeviceSetState(DEVICE_RENDERING_MODE, DEVICE_RENDERING_3D);

//				DeviceBegin();
				StatesManagerApply(&RenderStates);
				SceneManagerRender(Scene);
//				DeviceEnd();

				// ...

				break;
		}

//		DeviceSetState(DEVICE_RENDERING_MODE, DEVICE_RENDERING_2D);

//		DeviceBegin();

			// Render GUI
			// GuiRender();

			// Update the display
			// DisplayUpdate();


			// Render camera info
			#if COMPILE_TYPE == DEBUG_MODE
				if (StatusController == GAME_RUN)
					SceneManagerRenderDebug();
			#endif

//		DeviceEnd();

		// Display on window handle
		WindowDisplay();

		// Process input events
		WindowProcessEvents();

		#if COMPILE_TYPE == DEBUG_MODE
			//SystemSleep(5);
		#endif
	} while (StatusController != GAME_DESTROY);
}

////////////////////////////////////////////////////////////
/// Destroy and cleanup the application
////////////////////////////////////////////////////////////
bool GameDestroy()
{
	// Destroy the login
	LoginClose();

	// Delete the user
	UserDestroy();

	// Save config
	ConfigSave();

	// Destroy Video Device
	VideoDestroy();

	// Destroy GUI
	GuiDestroy();

	// Destroy Fonts
	FontDestroy();

	// Destroy scene
	SceneManagerDestroy(Scene);

	// Destroy textures
	TextureManagerDestroy();

	// Destroy graphical device
	DeviceDestroy();

	// Destroy Sound Buffer
	SoundBufferDestroy();

	// Destroy Audio Device
	AudioDestroyDevice();

	// Destroy the window handle
	WindowClose();

	// Destroy the protocol
	ProtocolDestroy();

	// Destroy cpu queries
	CPUDestroy();

	return true;
}

////////////////////////////////////////////////////////////
/// Set up the status of the game
////////////////////////////////////////////////////////////
void GameSetStatus(uint32 StatusController)
{
	switch (StatusController)
	{
		case GAME_INITIALIZE :

			break;

		case GAME_LOGIN :
			LoginOpen();

			break;

		case GAME_ACCOUNT :
			// Close the login
			LoginClose();

			UserGetData()->Logged = true;

			break;

		case GAME_RUN :
			// Terrain test

			break;

		case GAME_DESTROY :
			LoginClose();

			break;
	}

	// Set the status
    MutexLock(&GameStatusMutex);

	GameStatus = StatusController;

	MutexUnlock(&GameStatusMutex);
}

////////////////////////////////////////////////////////////
/// Get the status of the game
////////////////////////////////////////////////////////////
void GameGetStatus(uint32 * StatusController)
{
    MutexLock(&GameStatusMutex);

    *StatusController = GameStatus;

    MutexUnlock(&GameStatusMutex);
}
