


#define SIGNAL_EVENT_TYPE_SYNC			0x01 << 0x00
#define SIGNAL_EVENT_TYPE_ASYNC			0x01 << 0x01
#define SIGNAL_EVENT_TYPE_TASK			0x01 << 0x02
#define SIGNAL_EVENT_TYPE_TIMEOUT		0x01 << 0x03
#define SIGNAL_EVENT_TYPE_TIMER			0x01 << 0x04
#define SIGNAL_EVENT_TYPE_SYSTEM		0x01 << 0x05



typedef void (*EventFuncType)(void *);
typedef void (*EventProgressFuncType)(float);

struct EventData
{
	EventFuncType			Callback;			//< Callback(InputData)
	EventProgressFuncType	Progress;			//< Progress(CurrentProgress)
	EventFuncType			Termination;		//< Termination(OutputData)
	bool					Remove;				//< If true, event data will be auto-removed after dispatch
	uint32					Type;				//< Event type

	struct
	{
		union			//< Sync/Async data
		{
			struct
			{
				
			} Synchronous;		

			struct
			{
				
			} Asynchronous;
		};

		union			//< Related to function call mode
		{
			struct
			{

			} Task;

			struct
			{

			} Timeout;

			struct
			{
			
			} Timer;

			struct
			{
			
			} System;
		};
	} Attributes;
};

