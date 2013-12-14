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
#include <System/Log.h>
#include <System/Memory/General.h>

#include <string.h> // strcpy, strlen

////////////////////////////////////////////////////////////
/// Initialize the log manager
////////////////////////////////////////////////////////////
void LogManagerInitialize(struct LogManagerType * LogManager, LogCallback Callback)
{
	if (LogManager)
	{
		// Initialize log list
		LogManager->Callback = NULL;
		LogManager->First = LogManager->Last = NULL;
		LogManager->Count = 0;

		// Insert before setting the callback
		LogManagerWrite(LogManager, APPLICATION_NAME " " APPLICATION_VERSION, "Log manager initialized");
	
		// Set the callback function
		LogManager->Callback = Callback;
	}
}

////////////////////////////////////////////////////////////
/// Destroy the log manager
////////////////////////////////////////////////////////////
void LogManagerClear(struct LogManagerType * LogManager)
{
	if (LogManager)
	{
		struct LogEntryNode * Iterator = LogManager->First;

		while (Iterator != NULL)
		{
			struct LogEntryNode * Next = Iterator->Next;

			// Deallocate the data
			Deallocate(Iterator->Data.Time);
			Deallocate(Iterator->Data.Title);
			Deallocate(Iterator->Data.Description);

			// Deallocate the node
			Deallocate(Iterator);

			// Skip to the next node
			Iterator = Next;
		}

		LogManager->First = LogManager->Last = NULL;

		LogManager->Callback = NULL;
	}
}

////////////////////////////////////////////////////////////
/// Insert a new error in the list of errors
////////////////////////////////////////////////////////////
void LogManagerWrite(struct LogManagerType * LogManager, char * Title, char * Description)
{
	if (LogManager && Title && Description)
	{
		struct LogEntryNode * Node = (struct LogEntryNode*)Allocate(sizeof(struct LogEntryNode));

		// Get log data
		// Node->Data.Time = (char*)Allocate(sizeof(char) * strlen(Time)); -> todo: autogenerate
		Node->Data.Title = (char*)Allocate(sizeof(char) * strlen(Title));
		Node->Data.Description = (char*)Allocate(sizeof(char) * strlen(Description));

		// Initialize node
		Node->Next = Node->Prev = NULL;

		// Insert into the list
		if (LogManager->First == NULL)
		{
			// List empty insert first
			LogManager->First = LogManager->Last = Node;
		}
		else
		{
			// Put the node at the end
			LogManager->Last->Next = Node;
			Node->Prev = LogManager->Last;
			LogManager->Last = Node;
		}

		// Increment the count of logs
		LogManager->Count++;

		// Callback
		if (LogManager->Callback)
		{
			LogManager->Callback(&Node->Data);
		}
	}
}

////////////////////////////////////////////////////////////
/// Retrieve the error in the given position
////////////////////////////////////////////////////////////
struct LogEntryType * LogManagerRead(struct LogManagerType * LogManager, uint32 Position)
{
	if (LogManager && LogManager->First && Position < LogManager->Count)
	{
		struct LogEntryNode * Iterator = LogManager->First;
		uint32 i;

		// Skip to the position in the list
		for (i = 0; i < Position && Iterator != NULL; i++, Iterator = Iterator->Next);
			
		return &Iterator->Data;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Delete the error in the given Position
////////////////////////////////////////////////////////////
void LogManagerDelete(struct LogManagerType * LogManager, uint32 Position)
{
	if (LogManager && LogManager->First && Position < LogManager->Count)
	{
		struct LogEntryNode * Iterator = LogManager->First;
		uint32 i;

		// Skip to the position in the list
		for (i = 0; i < Position && Iterator != NULL; i++, Iterator = Iterator->Next);

		if (Iterator)
		{
			struct LogEntryNode * Prev, * Next;

			Prev = Iterator->Prev;
			Next = Iterator->Next;

			// Remove from list
			if (Prev)
			{
				if (Next)
				{
					Prev->Next = Next;
					Next->Prev = Prev;
				}
				else
				{
					Prev->Next = NULL;
					LogManager->Last = Prev;
				}
			}
			else
			{
				if (Next)
				{
					Next->Prev = NULL;
					LogManager->First = Next;
				}
				else
				{
					LogManager->First = LogManager->Last = NULL;
				}
			}

			// Deallocate the data
			Deallocate(Iterator->Data.Time);
			Deallocate(Iterator->Data.Title);
			Deallocate(Iterator->Data.Description);

			// Delete node
			Deallocate(Iterator);

			// Decrement the number of logs
			LogManager->Count--;
		}
	}
}

////////////////////////////////////////////////////////////
/// Converts the log to a buffer
////////////////////////////////////////////////////////////
void LogManagerToBuffer(struct LogManagerType * LogManager, char * Buffer, uint32 Size)
{
	if (LogManager && LogManager->First)
	{
		struct LogEntryNode * Iterator = LogManager->First;
		uint32 Count = 0;

		while (Iterator != NULL && Count < Size)
		{
			// Copy time
			strcpy(&Buffer[Count], Iterator->Data.Time);
			Count += strlen(Iterator->Data.Time);

			Buffer[Count++] = ' ';

			// Copy title
			strcpy(&Buffer[Count], Iterator->Data.Title);
			Count += strlen(Iterator->Data.Title);

			Buffer[Count++] = ' ';

			// Copy description
			strcpy(&Buffer[Count], Iterator->Data.Description);
			Count += strlen(Iterator->Data.Description);

			Buffer[Count++] = '\n';

			Iterator = Iterator->Next;
		}
	}
}
