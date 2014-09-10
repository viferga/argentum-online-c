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
#include <System/IOHelper.h>
#include <System/Memory/General.h>

#if PLATFORM_TYPE == PLATFORM_WINDOWS_NT && COMPILER_TYPE == COMPILER_MSVC

#include <System/Win32/vsscanf.win.c>

////////////////////////////////////////////////////////////
// String print helper method
////////////////////////////////////////////////////////////
void IOHelperStrPrint(char * str, const char * format, ...)
{
	// Argument list
	va_list ArgList;

	// Initialize the argument list
	va_start(ArgList, format);

	// sprintf arguments on string
	vsprintf_s(str, _vscprintf( format, ArgList ) + 1, format, ArgList);

	// Destroy argument list
	va_end(ArgList);
}

////////////////////////////////////////////////////////////
// String copy helper method
////////////////////////////////////////////////////////////
void IOHelperStrCpy(char * destination, const char * source)
{
    if (destination)
		strcpy_s(destination, strlen(source) + 1, source);
}

////////////////////////////////////////////////////////////
// Sscan helper method
////////////////////////////////////////////////////////////
int32 IOHelperSscan(const char * str, const char * format, ...)
{
	// Argument list
	va_list ArgList;
	int32	Count;

	// Initialize the argument list
	va_start(ArgList, format);

	// Scan
	Count = vsscanf(str, format, ArgList);

	// Destroy argument list
	va_end(ArgList);

	return Count;
}

////////////////////////////////////////////////////////////
// Open helper method
////////////////////////////////////////////////////////////
bool IOHelperOpen(FILE** pFile, const char * filename, const char * mode)
{
	fopen_s(pFile, filename, mode);

	if (!*pFile)
		return false;

	return true;
}

#else

#ifdef fopen
#   undef fopen
#endif

#include <stdio.h>

////////////////////////////////////////////////////////////
// Open helper method
////////////////////////////////////////////////////////////
bool IOHelperOpen(FILE** pFile, const char * filename, const char * mode)
{
	*pFile = fopen(filename, mode);

	if (*pFile == NULL)
		return false;

	return true;
}

#endif

////////////////////////////////////////////////////////////
// Read field helper method
////////////////////////////////////////////////////////////
void IOHelperReadField(char * Destination, char * Source, char Separator, uint32 Position)
{
	uint32 Count, Last = 0, Current = 0, SepCount = 0, Length = strlen(Source);

	for (Count = 0; Count < Length; Count++)
	{
		if (Source[Count] == Separator)
		{
			SepCount++;

			if (SepCount == Position)
				Last = Count;
		}

		if (SepCount == (Position + 1) || Count == (Length - 1))
		{
			Current = Count;
			break;
		}
	}

	if (Position == 0)
	{
		MemoryCopy(&Destination[0], &Source[Last], Current - Last);
		Destination[Current - Last] = NULLCHAR;
	}
	else
	{
		if (Current == (Length - 1))
		{
			MemoryCopy(&Destination[0], &Source[Last + 1], Current - Last);
			Destination[Current - Last] = NULLCHAR;
		}
		else
		{
			MemoryCopy(&Destination[0], &Source[Last + 1], Current - Last - 1);
			Destination[Current - Last - 1] = NULLCHAR;
		}
	}
}

// a time after...:
/*
bool readfield(char * src, char * dest, char del, unsigned int pos) {
	unsigned int del_count = 0;
	unsigned int i, j = 0;
	bool reading = false;

	// iterate through source string
	for (i = 0; i < strlen(src); i++) {
		// delimiter found
		if (src[i] == del) {
			del_count++;

			if (del_count == pos) {
				// position found, read
				reading = true;
			}

			if (del_count == (pos + 1)) {
				// parsing finished, return
				return true;
			}
		}

		if (reading) {
			// copy word
			dest[j] = src[i];
			j++;
		}
	}

	return false;
}
*/
