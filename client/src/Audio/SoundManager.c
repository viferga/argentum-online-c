////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Audio/SoundManager.h>
#include <Audio/OpenALHelper.h>
#include <System/IOHelper.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Member data
////////////////////////////////////////////////////////////
struct Sound	SoundData[SOUND_BUFFER_SIZE] = {{0}};	///< Sound buffer array
#if COMPILE_TYPE == DEBUG_MODE
	float 			SoundGeneralVolume = 0;			///< Sound volume (0 to 100)
#else
	float 			SoundGeneralVolume = 100;			///< Sound volume (0 to 100)
#endif

////////////////////////////////////////////////////////////
/// Destroy all sound data and buffer
////////////////////////////////////////////////////////////
void SoundBufferDestroy()
{
	int32 i = 0;

	for (i = 0; i < SOUND_BUFFER_SIZE; i++)
	{
		if (SoundData[i].Buffer != 0)
		{
			// Stop sound
			SoundStop(&SoundData[i]);

			// Delete source
			ALCheck(alDeleteSources(1, &SoundData[i].Source));

			// Delete buffer
			ALCheck(alDeleteBuffers(1, &SoundData[i].Buffer));

			// Free data
			Deallocate(SoundData[i].Samples);
		}
	}
}

////////////////////////////////////////////////////////////
/// Play sound from file into buffer
////////////////////////////////////////////////////////////
void SoundBufferPlay(char * File, bool Looping, float x, float y, float z)
{
	struct Sound * SoundPtr = NULL;

	SoundBufferLoad(&SoundPtr, File);

	if (SoundPtr && SoundPtr->Buffer != 0)
	{
		if (SoundStatus(SoundPtr) == Stopped)
		{
			// Set volume
			SoundVolume(SoundPtr, SoundGeneralVolume);

			// Set position
			SoundPosition(SoundPtr, x, y, z);

			// Set looping
			SoundLoop(SoundPtr, Looping);

			// Play sound
			SoundPlay(SoundPtr);
		}
	}
}

////////////////////////////////////////////////////////////
/// Load sound into buffer
////////////////////////////////////////////////////////////
void SoundBufferLoad(struct Sound ** SoundPtr, char * File)
{
	float  MinorTime = 0; // Minor time means the most old file
	uint32 Dimension = 0; // Dimension found
	int32 i = 0;

	// Search if the sound is loaded
	for (i = 0; i < SOUND_BUFFER_SIZE; i++)
	{
		if (SoundData[i].File != NULL)
		{
			if (strcmp(SoundData[i].File, File) == 0)
			{
				// The sound is loaded.. just play it
				*SoundPtr = &SoundData[i];
				return;
			}
		}
	}

	// Search deallocate sound
	for (i = 0; i < SOUND_BUFFER_SIZE; i++)
	{
		if (SoundData[i].Buffer == 0)
		{
			bool Loaded = false;

			// Load sound
			if (SOUND_FROM_MEMORY)
			{
				char * BufferData;
				uint32 BufferSize;

				// Load buffer from pack
				// if (!PackLoadData(File, BufferData, &BufferSize))
				// {
				//	return;
				// }

				// Load buffer data from memory
				if (SoundFileOpenReadFromMemory(&SoundData[i], BufferData, BufferSize))
				{
					// Destroy data
					Deallocate(BufferData);
					Loaded = true;
				}
			}
			else
			{
				if (SoundFileOpenReadFromFile(&SoundData[i], File))
				{
					Loaded = true;
				}
			}

			if (Loaded == true)
			{
				strcpy(SoundData[i].File, File);
				*SoundPtr = &SoundData[i];
				return;
			}
		}
	}

	// Search last used
	for (i = 0; i < SOUND_BUFFER_SIZE; i++)
	{
		if (SoundStatus(&SoundData[i]) == Stopped)
		{
			if (SoundData[i].Time < MinorTime)
			{
				MinorTime = SoundData[i].Time;
				Dimension = i;
			}
		}
	}

	if (MinorTime != 0.0f)
	{
		if (SoundData[Dimension].Buffer != 0)
		{
			// Remove data from the previous sound
			ALCheck(alDeleteBuffers(1, &SoundData[Dimension].Buffer));

			// Delete source
			ALCheck(alDeleteSources(1, &SoundData[Dimension].Source));
		}

		// Return last used
		*SoundPtr = &SoundData[Dimension];
	}
	else
	{
		// There isn't sounds available
		*SoundPtr = NULL;
	}
}

////////////////////////////////////////////////////////////
/// Stop all sounds from buffer
////////////////////////////////////////////////////////////
void SoundBufferStop()
{
	int32 i = 0;

	for (i = 0; i < SOUND_BUFFER_SIZE; i++)
	{
		if (SoundData[i].Buffer != 0)
		{
			// Stop sound
			SoundStop(&SoundData[i]);
		}
	}
}

////////////////////////////////////////////////////////////
/// Stop a sound by its file name
////////////////////////////////////////////////////////////
void SoundBufferStopByFile(char * File)
{
	int32 i = 0;

	for (i = 0; i < SOUND_BUFFER_SIZE; i++)
	{
		if (SoundData[i].Buffer != 0 && (strcmp(SoundData[i].File, File) == 0))
		{
			// Stop sound
			SoundStop(&SoundData[i]);
		}
	}
}

////////////////////////////////////////////////////////////
/// Update sounds volume
////////////////////////////////////////////////////////////
void SoundBufferVolume(float Volume)
{
	int32 i = 0;

	for (i = 0; i < SOUND_BUFFER_SIZE; i++)
	{
		if (SoundData[i].Buffer != 0)
		{
			// Set volume sound
			SoundVolume(&SoundData[i], Volume);
		}
	}

	SoundGeneralVolume = Volume;
}

////////////////////////////////////////////////////////////
/// Move the listener position
////////////////////////////////////////////////////////////
void SoundBufferMoveListener(float x, float y, float z)
{

}
