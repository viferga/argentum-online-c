////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Application.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
Mutex	AppMutex;		///< Application mutex
bool	AppRun;			///< Application switch

////////////////////////////////////////////////////////////
/// Initialize the application
////////////////////////////////////////////////////////////
bool ApplicationInitialize()
{
	// Initialize mutex
	MutexInitialize(&AppMutex);

	// Start it
	AppSetRun(false);

	// Platform Initialize
	#if PLATFORM_TYPE == PLATFORM_MACOS
		InitializeWorkingDirectory(); // Specific in MacOSlo
	#endif

	// Initialize database
	if (!DataBaseInitialize())
		return false;

	// Initialize timer manager (1ms of delay by default)
	if (!TimerManagerInitialize(1.0f))
		return false;

	// Initialize users
	if (!UsersInitialize())
		return false;

	// Initialize protocol
	if (!ProtocolInitialize(12993))
		return false;

	// Initialize console
	if (!ConsoleInitialize())
		return false;

	// Run it
	AppSetRun(true);

	return true;
}

////////////////////////////////////////////////////////////
/// Run the application
////////////////////////////////////////////////////////////
void ApplicationRun()
{
	while (AppRun)
	{

		#if (COMPILE_TYPE == DEBUG_MODE)
			SystemSleep(10.0f);
		#endif
	}
}

////////////////////////////////////////////////////////////
/// Destroy the application
////////////////////////////////////////////////////////////
bool ApplicationDestroy()
{
	// Destroy console
	ConsoleDestroy();

	// Destroy protocol
	ProtocolDestroy();

	// Destroy users
	if (!UsersDestroy())
		return false;

	// Destroy timer manager
	TimerManagerDestroy();

	// Destroy database
	if (!DataBaseDestroy())
		return false;
	
	return true;
}

////////////////////////////////////////////////////////////
/// Set the state of the application
////////////////////////////////////////////////////////////
void AppSetRun(bool value)
{
	MutexLock(&AppMutex);
	AppRun = value;
	MutexUnlock(&AppMutex);
}
