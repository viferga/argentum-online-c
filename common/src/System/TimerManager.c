////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <System/TimerManager.h>
#include <System/Platform.h>
#include <System/Thread.h>
#include <System/Condition.h>
#include <System/Mutex.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define TIMERS_MAX_SIZE		0x20
#define TIMERS_INVALID_ID	0xFFFFFFFF

////////////////////////////////////////////////////////////
// Member Data
////////////////////////////////////////////////////////////
struct TimerNode
{
	struct Timer	Impl;			///< Timer object
	float			Interval;		///< Timer interval

	Thread			ThreadData;		///< Thread callback
	Mutex			MutexData;		///< Mutex callback
	Condition		ConditionData;	///< Condition callback
	
	CallbackType	Callback;		///< Callback function

	bool			Period;			///< If true, timer restarts when period ends
	bool			Remove;			///< If true, timer will be auto-removed
};

// todo:
//	sort in descendend
//		when the task is launch, save offset
//		interval + (initial_time % interval)
//		sort the Id array

//	in the coordinator
//		if (elapsed_time < timer[i].interval)
//			exit for


struct TimerManagerData
{
	uint32				Count;						///< Current timers working
	struct TimerNode	Timers[TIMERS_MAX_SIZE];	///< Vector of timers
	uint32				Id[TIMERS_MAX_SIZE];		///< Map ids to timers vector (todo: sort it in descendent interval order)
	//Mutex				MutexData;					///< Mutex for timers
	Thread				ThreadData;					///< Thread for updating timers
	float				Delay;						///< Delay the updating
	bool				Run;						///< Run thread worker	
} TimerManager;

////////////////////////////////////////////////////////////
/// Initialize a timer
////////////////////////////////////////////////////////////
void TimerNodeInitialize(struct TimerNode * Timer)
{
	TimerClear(&Timer->Impl);

	Timer->Interval = 0.0f;
	Timer->Callback = NULL;
	Timer->Period = false;
	Timer->Remove = false;

	MutexInitialize(&Timer->MutexData);

	ConditionInitialize(&Timer->ConditionData);
}

////////////////////////////////////////////////////////////
/// Shutdown a timer (wait until thread finishes)
////////////////////////////////////////////////////////////
void TimerNodeShutdown(struct TimerNode * Timer)
{
	ConditionBroadcast(&Timer->ConditionData);

	MutexLock(&Timer->MutexData);

	TimerClear(&Timer->Impl);

	Timer->Interval = 0.0f;
	Timer->Period = false;
	
	Timer->Callback = NULL;
	Timer->Remove = false;

	MutexUnlock(&Timer->MutexData);

	ThreadWait(&Timer->ThreadData);

	ThreadTerminate(&Timer->ThreadData);
}

////////////////////////////////////////////////////////////
/// Destroy a timer (wait until thread finishes)
////////////////////////////////////////////////////////////
void TimerNodeDestroy(struct TimerNode * Timer)
{
	ConditionDestroy(&Timer->ConditionData);

	MutexDestroy(&Timer->MutexData);
}

////////////////////////////////////////////////////////////
/// Generic routine of a timer
////////////////////////////////////////////////////////////
void TimerNodeRoutine(void * UserData)
{
	struct TimerNode *	Timer			= (struct TimerNode*)UserData;
	bool				RunTimerRoutine	= true;

	while (RunTimerRoutine)
	{
		MutexLock(&Timer->MutexData);

		if (Timer->Interval > 0.0f)
		{
			ConditionWait(&Timer->ConditionData, &Timer->MutexData);

			Timer->Callback();

			RunTimerRoutine = Timer->Period;
		}
		else
		{
			RunTimerRoutine = false;
		}
		
		Timer->Remove = !RunTimerRoutine;

		MutexUnlock(&Timer->MutexData);
	}
}

////////////////////////////////////////////////////////////
/// Launches the thread of timer
////////////////////////////////////////////////////////////
void TimerNodeLaunch(struct TimerNode * Timer, float Interval, CallbackType Callback, bool Period)
{
	Timer->Interval	= Interval;
	Timer->Callback	= Callback;
	Timer->Period	= Period;
	Timer->Remove	= false;

	TimerReset(&Timer->Impl);

	ThreadLaunch(&Timer->ThreadData, (FuncType)&TimerNodeRoutine, (void*)Timer);
}

////////////////////////////////////////////////////////////
/// Coordinator thread of all timers
////////////////////////////////////////////////////////////
void TimerManagerRoutine(void * UserData)
{
	struct TimerManagerData *	Manager				= (struct TimerManagerData*)UserData;
	bool						RunManagerRoutine	= false;
	uint32	i;

	do
	{
//		MutexLock(&Manager->MutexData);

		// Update timers
		for (i = 0; i < Manager->Count; i++)
		{
			//MutexLock(&Manager->Timers[Manager->Id[i]].MutexData);

			if (Manager->Timers[Manager->Id[i]].Remove == false)
			{
				if (TimerCheck(&Manager->Timers[Manager->Id[i]].Impl, Manager->Timers[Manager->Id[i]].Interval))
				{
					ConditionSignal(&Manager->Timers[Manager->Id[i]].ConditionData);
				}
			}
			else
			{
				Manager->Timers[Manager->Id[i]].Remove = false;

				// Remove
				if (Manager->Timers[Manager->Id[i]].Interval != 0.0f)
				{
					TimerNodeShutdown(&Manager->Timers[Manager->Id[i]]);
				}

				if (i != (--Manager->Count))
				{
					Manager->Id[i] = Manager->Id[Manager->Count];
				}

				Manager->Id[Manager->Count] = TIMERS_INVALID_ID;
			}

			//MutexUnlock(&Manager->Timers[Manager->Id[i]].MutexData);
		}

		RunManagerRoutine = Manager->Run;

		if (Manager->Delay)
		{
			float Delay = Manager->Delay;

//			MutexUnlock(&Manager->MutexData);

			SystemSleep(Delay);
		}
		else
		{
//			MutexUnlock(&Manager->MutexData);
		}

	} while (RunManagerRoutine);

}

////////////////////////////////////////////////////////////
/// Initialize all timers
////////////////////////////////////////////////////////////
bool TimerManagerInitialize(float Delay)
{
	uint32 i;

	for (i = 0; i < TIMERS_MAX_SIZE; i++)
	{
		TimerNodeInitialize(&TimerManager.Timers[i]);

		TimerManager.Id[i] = TIMERS_INVALID_ID;
	}

	TimerManager.Delay = Delay;
	TimerManager.Count = 0;
	TimerManager.Run = true;

//	MutexInitialize(&TimerManager.MutexData);

	ThreadLaunch(&TimerManager.ThreadData, (FuncType)&TimerManagerRoutine, (void*)&TimerManager);

	return true;
}

////////////////////////////////////////////////////////////
/// Destroy all timers
////////////////////////////////////////////////////////////
void TimerManagerDestroy()
{
	uint32 i;

//	MutexLock(&TimerManager.MutexData);

	TimerManager.Run = false;

	for (i = 0; i < TIMERS_MAX_SIZE; i++)
	{
		if (TimerManager.Timers[i].Interval > 0.0f)
		{
			TimerNodeShutdown(&TimerManager.Timers[i]);
		}
		else
		{
			// Ensure thread is finished
			ThreadTerminate(&TimerManager.Timers[i].ThreadData);
		}

		TimerNodeDestroy(&TimerManager.Timers[i]);

		TimerManager.Id[i] = TIMERS_INVALID_ID;
	}

	TimerManager.Delay = 0.0f;
	TimerManager.Count = 0;

//	MutexUnlock(&TimerManager.MutexData);

	ThreadWait(&TimerManager.ThreadData);

//	MutexDestroy(&TimerManager.MutexData);
}

////////////////////////////////////////////////////////////
// Gets a free bucket in the array
////////////////////////////////////////////////////////////
uint32 TimerManagerGetShutdownId()
{
	uint32 i;

	for (i = 0; i < TIMERS_MAX_SIZE; i++)
	{
		if (TimerManager.Timers[i].Interval == 0.0f)
		{
			return i;
		}
	}

	return TIMERS_INVALID_ID;
}

////////////////////////////////////////////////////////////
// Add a timer to the manager
////////////////////////////////////////////////////////////
uint32 TimerManagerAdd(float Interval, CallbackType Callback, bool Period)
{
//	MutexLock(&TimerManager.MutexData);

	if (TimerManager.Count < TIMERS_MAX_SIZE)
	{
		uint32 ShutdownId = TimerManagerGetShutdownId();

		if (ShutdownId != TIMERS_INVALID_ID)
		{
			TimerManager.Id[TimerManager.Count++] = ShutdownId;

			TimerNodeLaunch(&TimerManager.Timers[ShutdownId], Interval, Callback, Period);
		}

//		MutexUnlock(&TimerManager.MutexData);
	
		return ShutdownId;
	}

//	MutexUnlock(&TimerManager.MutexData);
	
	return TIMERS_INVALID_ID;
}

////////////////////////////////////////////////////////////
// Modify the interval of a timer in the manager
////////////////////////////////////////////////////////////
void TimerManagerSet(uint32 Id, float Interval)
{
//	MutexLock(&TimerManager.MutexData);

	// todo

	if (TimerManager.Count > 0 && Id != TIMERS_INVALID_ID)
	{
		//if (TimerManager.Timers[Id].Interval != 0.0f)
		//{
		MutexLock(&TimerManager.Timers[Id].MutexData);

		TimerReset(&TimerManager.Timers[Id].Impl);

		TimerManager.Timers[Id].Interval = Interval;

		MutexUnlock(&TimerManager.Timers[Id].MutexData);
		//}
	}

//	MutexUnlock(&TimerManager.MutexData);
}

////////////////////////////////////////////////////////////
// Remove a timer to the manager
////////////////////////////////////////////////////////////
void TimerManagerRemove(uint32 Id)
{
//	MutexLock(&TimerManager.MutexData);

	if (Id != TIMERS_INVALID_ID)
	{
		uint32 i;

		for (i = 0; i < TimerManager.Count; i++)
		{
			if (TimerManager.Id[i] == Id)
			{
				if (TimerManager.Timers[Id].Interval != 0.0f)
				{
					TimerNodeShutdown(&TimerManager.Timers[Id]);
				}

				if (i != (--TimerManager.Count))
				{
					TimerManager.Id[i] = TimerManager.Id[TimerManager.Count];
				}

				TimerManager.Id[TimerManager.Count] = TIMERS_INVALID_ID;

//				MutexUnlock(&TimerManager.MutexData);

				return;
			}
		}
	}
		
//	MutexUnlock(&TimerManager.MutexData);
}
