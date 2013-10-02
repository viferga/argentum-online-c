////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/Timers.h>
#include <System/Platform.h>
#include <System/Thread.h>
#include <System/Condition.h>
#include <System/Mutex.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TIMERS_MAX_SIZE	0x20

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct TimerData
{
	// todo: remove lastTick by struct Timer (System)

	uint32			Interval;		///< Timer interval
	uint32			LastTick;		///< Beginning of the period

	Thread			ThreadData;		///< Thread callback
	Mutex			MutexData;		///< Mutex callback
	Condition		ConditionData;	///< Condition callback
	
	CallbackType	Callback;		///< Callback function

	bool			Period;			///< If true, timer restarts when period ends
};

struct TimerManagerData
{
	uint32				Count;						///< Current timers working
	struct TimerData	Timers[TIMERS_MAX_SIZE];	///< Vector of timmers
	Mutex				MutexData;					///< Mutex for timmers
	Thread				ThreadData;					///< Thread for updating timmers
	uint32				Delay;						///< Delay the updating
	bool				Run;
} TimerManager;

////////////////////////////////////////////////////////////
/// Initialize a timer
////////////////////////////////////////////////////////////
void TimerInitialize(struct TimerData * Timer)
{
	Timer->Interval = Timer->LastTick = 0;
	Timer->Callback = NULL;
	Timer->Period = false;

	MutexInitialize(&Timer->MutexData);

	ConditionInitialize(&Timer->ConditionData);
}

////////////////////////////////////////////////////////////
/// Destroy a timer (wait until thread finishes)
////////////////////////////////////////////////////////////
void TimerDestroy(struct TimerData * Timer)
{
	/*TimerManager.Timers[i].Condition = false*/

	ThreadWait(&Timer->ThreadData);

	ConditionDestroy(&Timer->ConditionData);

	Timer->Interval = Timer->LastTick = 0;
	Timer->Callback = NULL;
	Timer->Period = false;
}

////////////////////////////////////////////////////////////
/// Generic routine of a timer
////////////////////////////////////////////////////////////
void TimerRoutine(void * UserData)
{
	struct TimerData * Timer = (struct TimerData*)UserData;

	while (Timer->Interval > 0)
	{
		MutexLock(&Timer->MutexData);

		ConditionWait(&Timer->ConditionData, &Timer->MutexData);
		
		Timer->Callback();

		MutexUnlock(&Timer->MutexData);
	}
}

////////////////////////////////////////////////////////////
/// Launches the thread of timer
////////////////////////////////////////////////////////////
void TimerLaunch(struct TimerData * Timer)
{
	ThreadLaunch(&Timer->ThreadData, (FuncType)&TimerRoutine, (void*)Timer);
}

////////////////////////////////////////////////////////////
/// Coordinator thread of all timers
////////////////////////////////////////////////////////////
void TimersRoutine(void * UserData)
{
	struct TimerManagerData * Manager = (struct TimerManagerData*)UserData;
	bool Run = false;

	do {
		uint32 i;

		MutexLock(&Manager->MutexData);

		// Update timers
		for (i = 0; i < Manager->Count; i++)
		{
			if (/* tick */)
			{
				// condition matches
				// Manager->Timers[i].

				if (Manager->Timers[i].Period)
				{
					Manager->Timers[i].LastTick = SystemGetTime();
				}
				else
				{
					// remove timer from list
				}
			}
		}

		Run = Manager->Run;

		if (Manager->Delay)
		{
			uint32 Delay = Manager->Delay;

			MutexUnlock(&Manager->MutexData);

			SystemSleep(Delay);
		}
		else
		{
			MutexUnlock(&Manager->MutexData);
		}

	} while (Run);

}

////////////////////////////////////////////////////////////
/// Initialize all timers
////////////////////////////////////////////////////////////
bool TimersInitialize(uint32 Delay)
{
	uint32 i;

	for (i = 0; i < TIMERS_MAX_SIZE; i++)
	{
		TimerInitialize(&TimerManager.Timers[i]);
	}

	TimerManager.Delay = Delay;
	TimerManager.Count = 0;
	TimerManager.Run = true;

	MutexInitialize(&TimerManager.MutexData);

	ThreadLaunch(&TimerManager.ThreadData, (FuncType)&TimersRoutine, (void*)&TimerManager);

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy all timers
////////////////////////////////////////////////////////////
void TimersDestroy()
{
	uint32 i;

	MutexLock(&TimerManager.MutexData);

	TimerManager.Run = false;

	for (i = 0; i < TimerManager.Count; i++)
	{
		TimerDestroy(&TimerManager.Timers[i]);
	}

	TimerManager.Delay = TimerManager.Count = 0;

	MutexUnlock(&TimerManager.MutexData);

	ThreadWait(&TimerManager.ThreadData);

	MutexDestroy(&TimerManager.MutexData);
}