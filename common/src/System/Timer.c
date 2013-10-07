////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <System/Timer.h>
#include <System/Platform.h>

////////////////////////////////////////////////////////////
// Clears the timer
////////////////////////////////////////////////////////////
void TimerClear(struct Timer * TimerData)
{
	TimerData->ElapsedTime = TimerData->LastCounter = 0.0f;
}

////////////////////////////////////////////////////////////
// Reset the timer to 0
////////////////////////////////////////////////////////////
void TimerReset(struct Timer * TimerData)
{
	// Update elapsed time
	TimerData->ElapsedTime = SystemGetTime();

	// Reset
	TimerData->LastCounter = TimerData->ElapsedTime;
}

////////////////////////////////////////////////////////////
// Check time
////////////////////////////////////////////////////////////
bool TimerCheck(struct Timer * TimerData, float Interval)
{
	// Update elapsed time
	TimerData->ElapsedTime = SystemGetTime();

	if (TimerData->ElapsedTime - TimerData->LastCounter >= Interval)
	{
		// Reset
		TimerData->LastCounter = TimerData->ElapsedTime;
		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
// Check time by specified elapsed time
////////////////////////////////////////////////////////////
bool TimerCheckEx(struct Timer * TimerData, float ElapsedTime, float Interval)
{
	// Update elapsed time
	TimerData->ElapsedTime = ElapsedTime;

	if (TimerData->ElapsedTime - TimerData->LastCounter >= Interval)
	{
		// Reset
		TimerData->LastCounter = TimerData->ElapsedTime;
		return true;
	}

	return false;
}

////////////////////////////////////////////////////////////
// Return time of timer
////////////////////////////////////////////////////////////
float TimerGetTime(struct Timer * TimerData)
{
	// Update elapsed time
	TimerData->ElapsedTime = SystemGetTime();

	return (TimerData->ElapsedTime - TimerData->LastCounter);
}
