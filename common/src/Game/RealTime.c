////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Game/RealTime.h>

////////////////////////////////////////////////////////////
/// Initializes real time from path
////////////////////////////////////////////////////////////
bool RealTimeInitialize(struct RealTimeData * RealTime, char * Path)
{
	if (Path != NULL)
	{
		// todo: load from binary file

		return true;
	}
	
	// Initialize data by default otherwise
	RealTime->Milliseconds = RealTime->Year = 0;
	RealTime->Seconds = RealTime->Minutes = RealTime->Hour = RealTime->Day = RealTime->Month = 0;
	RealTime->MultiplyFactor = 1;

	return false;
}


////////////////////////////////////////////////////////////
/// Update real time from given adder
////////////////////////////////////////////////////////////
void RealTimeUpdate(struct RealTimeData * RealTime, uint32 TimeAdder)
{
	RealTime->Milliseconds	+= (TimeAdder * RealTime->MultiplyFactor);

	RealTime->Seconds		+= RealTime->Milliseconds / 1000;
	RealTime->Minutes		+= RealTime->Seconds / 60;
	RealTime->Hour			+= RealTime->Seconds / 60;
	RealTime->Day			+= RealTime->Hour / 24;
	RealTime->Month			+= RealTime->Day / 30;
	RealTime->Year			+= RealTime->Month / 12;

	RealTime->Milliseconds	%= 1000;
	RealTime->Seconds		%= 60;
	RealTime->Minutes		%= 60;
	RealTime->Hour			%= 24;
	RealTime->Day			%= 30;
	RealTime->Month			%= 12;
}

////////////////////////////////////////////////////////////
/// Destroy real time (if valid path it's stored in file)
////////////////////////////////////////////////////////////
bool RealTimeDestroy(struct RealTimeData * RealTime, char * Path)
{
	if (Path != NULL)
	{
		// todo: store into binary file

		return true;
	}

	return false;
}