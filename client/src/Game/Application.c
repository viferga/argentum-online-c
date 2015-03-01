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
#include <Game/Application.h>

#include <Network/Protocol.h>		///< Network includes (must be first because of Win32)

#include <System/Platform.h>		///< Platform SO includes
#include <System/Thread.h>
#include <System/Mutex.h>
#include <System/CPUInfo.h>

#include <Math/General.h>			///< Math includes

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
#include <Game/MainMenu.h>
#include <Graphics/Index.h>
#include <Game/Display.h>
#include <Game/User.h>
#include <Game/Input.h>

#include <Gui/WindowManager.h>		///< GUI includes
#include <Gui/WindowParser.h>

#include <World/SceneManager.h>		///< World includes

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define GAME_RUN_UPDATE_TIME 16.6f

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
uint32	GameStatus		= GAME_DESTROY;	///< Game status controller
Mutex   GameStatusMutex;                ///< Game status mutex
Thread  GameEventsThread;               ///< Game event update thread

struct Timer		AppTimer;
struct CameraType *	Camera;
Mutex				CameraMutex;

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

	// Initialize the camera mutex
	MutexInitialize(&CameraMutex);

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
	//DefaultMode.Width = 1024;
	//DefaultMode.Height = 768;
	DefaultMode.Width = 1152;
	DefaultMode.Height = 864;
	DefaultMode.BitsPerPixel = ConfigGet()->BitsPerPixel;

	Settings.DepthBits = 24;
	Settings.StencilBits = 8;
	Settings.AntialiasingLevel = 0;

	if (!WindowCreate(&DefaultMode,
					  APPLICATION_NAME,
					  #if COMPILE_TYPE == DEBUG_MODE
						Resize,
					  #else
						ConfigGet()->WindowStyle,
					  #endif
					  &Settings))
        return false;

	// Set the processor affinity
	#if COMPILE_TYPE == DEBUG_MODE
		// SystemSetProcessorAffinity();
    #endif

	#if COMPILE_TYPE == DEBUG_MODE
        WindowShowMouseCursor(true);
    #else
        WindowShowMouseCursor(false);
    #endif

	DeviceUseVerticalSync(DeviceGet(), ConfigGet()->Vsync);

	// Initialize Fonts
	FontInitialize();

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

	// Gui initialization block
	{
		// Register maps to templating the script
		GuiParserRegisterMap(GUI_PARSER_MAP_LANG_ID, (WindowParserMapFunc)&LanguageMessageGet);
		GuiParserRegisterMap(GUI_PARSER_MAP_CONFIG_ID, (WindowParserMapFunc)&ConfigToString);

		// Register the login
		LoginRegister();

		// Register the main menu
		MainMenuRegister();

		// Initialize the gui
		GuiInitialize(ConfigGet()->GuiTemplate);

		// Initialize the login
		LoginInitialize();

		// Initialize the main menu
		MainMenuInitialize();
	}

	// World initialization block
	{
		EntitySystemInitialize();
	}

	// Set status to intro
	#if COMPILE_TYPE == RELEASE_MODE
		GameSetStatus(GAME_INTRO);
	#else
		//GameSetStatus(GAME_LOGIN);
		
		GameSetStatus(GAME_RUN);
		{
			struct Vector3f Target = { 0.0f, 400.0f, 400.0f };
			struct Vector3f Eye = { 0.0f, 0.0f, 0.0f };
			struct Vector3f Up = { 0.0f, 1.0f, 0.0f };

			// Create camera
			Camera = CameraCreate();

			// Initialize scene
			if (!Camera || !SceneManagerCreate(0))
				return false;

			// Reset camera
			CameraPerspective(Camera, CAMERA_DEFAULT_FOVX, (float)(WindowWidth) / (float)(WindowHeight), CAMERA_DEFAULT_ZNEAR, CAMERA_DEFAULT_ZFAR);

			// CameraLookAtTarget(Camera, &Target);

			CameraLookAt(Camera, &Eye, &Target, &Up);

			CameraUpdateFrustum(Camera);
		}

	#endif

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
			case GAME_INTRO :
			{
				if (Evt.Key.Code == Return)
					GameSetStatus(GAME_LOGIN);

				if (Evt.Key.Code == Esc)
					GameSetStatus(GAME_DESTROY);

				break;
			}

			case GAME_LOGIN :
			{
				if (Evt.Key.Code == Esc)
					GameSetStatus(GAME_DESTROY);

				break;
			}

			case GAME_ACCOUNT :
			{
				if (Evt.Key.Code == Esc)
					GameSetStatus(GAME_LOGIN);

				break;
			}

			case GAME_RUN :
			{
				float ElapsedTime = TimerGetTime(&AppTimer);

				if (Evt.Key.Code == Esc)
				{
					GameSetStatus(GAME_ACCOUNT);
				}

				if (GuiKeyboardAvailable() && ElapsedTime > GAME_RUN_UPDATE_TIME)
				{
					InputUpdateMovement();

					MutexLock(&CameraMutex);

					CameraUpdate(Camera, ElapsedTime * 0.22f);

					MutexUnlock(&CameraMutex);

					SceneUpdate(SceneManagerGet(0), ElapsedTime);

					TimerReset(&AppTimer);
				}

				if (Evt.Key.Code == Y)
				{
					MutexLock(&CameraMutex);

					CameraRotate(Camera, 6.01f, 0.0f);

					MutexUnlock(&CameraMutex);
				}
				else
				{
					MutexLock(&CameraMutex);

					CameraRotate(Camera, 0.0f, 0.0f);

					MutexUnlock(&CameraMutex);
				}

				if (Evt.Key.Code == F1)
					TextureScreenShot(WindowWidth, WindowHeight);

				break;
			}
		}

        // Compute the user interface
        GuiUpdate(&Evt);

		// Clear events
		WindowClearEvent();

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
		DeviceClear(DeviceGet(), true, false);

		// Get the game status
		GameGetStatus(&StatusController);

		// Check keys
		switch (StatusController)
		{
			case GAME_INTRO :
			{
				// Set orthogonal projection
				DeviceSetMatrixOrthogonal(DeviceGet());

				DeviceBegin(DeviceGet());
					DeviceSetState(DeviceGet(), DEVICE_RENDERING_2D);

					// Show intro
					IntroShow();
				DeviceEnd(DeviceGet());

				break;
			}

			case GAME_LOGIN :
			{
				// Set orthogonal projection
				DeviceSetMatrixOrthogonal(DeviceGet());

				DeviceBegin(DeviceGet());
					DeviceSetState(DeviceGet(), DEVICE_RENDERING_2D | DEVICE_RENDERING_ALPHA);

					// Render game login
					LoginRender();
				DeviceEnd(DeviceGet());

				break;
			}

			case GAME_ACCOUNT :
			{
				// Set orthogonal projection
				DeviceSetMatrixOrthogonal(DeviceGet());

				DeviceBegin(DeviceGet());
					DeviceSetState(DeviceGet(), DEVICE_RENDERING_2D | DEVICE_RENDERING_ALPHA);

					// Render game account
					AccountRender();
				DeviceEnd(DeviceGet());

				break;
			}

			case GAME_RUN :
			{
				// Set up camera view projection
				MutexLock(&CameraMutex);

				CameraMatrixApplyMatrix(Camera);

				MutexUnlock(&CameraMutex);

				DeviceBegin(DeviceGet());
					DeviceSetState(DeviceGet(), DEVICE_RENDERING_3D);

					// Render scene
					SceneRender(SceneManagerGet(0), Camera);

				DeviceEnd(DeviceGet());

				break;
			}
		}

		// Set orthogonal projection
		DeviceSetMatrixOrthogonal(DeviceGet());

		DeviceBegin(DeviceGet());
			DeviceSetState(DeviceGet(), DEVICE_RENDERING_2D | DEVICE_RENDERING_ALPHA);

			// Render GUI
			GuiRender();

			// Update the display
			DisplayUpdate();


			// Render camera info
			//#if COMPILE_TYPE == DEBUG_MODE
			//	if (StatusController == GAME_RUN)
			//		SceneManagerRenderDebug();
			//#endif

		DeviceEnd(DeviceGet());

		// Display on window handle
		WindowDisplay();

		// Process input events
		WindowProcessEvents();

		#if COMPILE_TYPE == DEBUG_MODE
		//	SystemSleep(5);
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

	// World destruction block
	{

		// Destroy camera
		CameraDestroy(Camera);

		// Destroy camera mutex
		MutexDestroy(&CameraMutex);

		// Destroy entity system
		EntitySystemDestroy();

		// ...

		// Destroy scene
		//SceneManagerDestroy(Scene);
	}

	// Destroy Fonts
	FontDestroy();

	// Destroy textures
	TextureManagerDestroy();

	// Destroy graphical device
	DeviceDestroy(DeviceGet());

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

	// Destroy game mutex
	MutexDestroy(&GameStatusMutex);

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

			//UserGetData()->Logged = true;

			break;

		case GAME_RUN :
			// Open main menu
			MainMenuOpen();

			break;

		case GAME_DESTROY :
			LoginClose();
			MainMenuClose();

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
