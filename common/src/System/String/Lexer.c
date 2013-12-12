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
#include <System/String/Lexer.h>
#include <System/Memory/General.h>
#include <string.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define LEXER_BASE_ALLOC 16

////////////////////////////////////////////////////////////
// Helper functions
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Add the current char to the Item and reads the next
////////////////////////////////////////////////////////////
static void LexerAccept(struct Lexer * LexPtr)
{
	if (!LexerOff(LexPtr) && LexPtr->HasCurrent)
	{
		bconchar(LexPtr->Item, LexPtr->Current);

		// Read
		LexPtr->Current = fgetc(LexPtr->Input);
	}
}

////////////////////////////////////////////////////////////
/// Get a character from the input
////////////////////////////////////////////////////////////
static void LexerLookahead(struct Lexer * LexPtr)
{	
	if (LexPtr != NULL && !LexerOff(LexPtr) && !LexPtr->HasCurrent)
	{
		// Read
		LexPtr->Current = fgetc(LexPtr->Input);
		LexPtr->HasCurrent = true;
	}
}

////////////////////////////////////////////////////////////
/// Create a new item
////////////////////////////////////////////////////////////
static void LexerItemCreate(struct Lexer * LexPtr)
{
	if (LexPtr == NULL)
		return;
	
	if (LexPtr->OwnItem)
		btrunc(LexPtr->Item, 0);
	else
		// Do not destroy the item
		LexPtr->Item = bfromcstralloc(LEXER_BASE_ALLOC, "");

	LexPtr->OwnItem = true;
}

////////////////////////////////////////////////////////////
/// Lexer initializer (the FILE have to be opened)
////////////////////////////////////////////////////////////
struct Lexer * LexerCreate(FILE * File)
{
	struct Lexer * Result = NULL;

	if (File != NULL)
	{
		Result = (struct Lexer*)Allocate(sizeof(struct Lexer));

		if (Result != NULL)
		{
			Result->Input		= File;
			Result->Current		= EOF;
			Result->HasCurrent	= false;
			Result->Item		= bfromcstralloc(LEXER_BASE_ALLOC, "");
			Result->OwnItem		= true;
			Result->Off			= false;
			Result->Started		= false;
		}
	}

	return Result;
}

////////////////////////////////////////////////////////////
/// Lexer destructor (it doesn't close the file)
////////////////////////////////////////////////////////////
void LexerDestroy(struct Lexer * LexPtr)
{
	if (LexPtr == NULL)
		return;

	if (LexPtr->OwnItem)
		bdestroy(LexPtr->Item);
	
	Deallocate(LexPtr);
}

////////////////////////////////////////////////////////////
/// Returns the last string read by the lexer
////////////////////////////////////////////////////////////
bstring LexerItemGet(struct Lexer * LexPtr)
{
	if (LexPtr != NULL && !LexerOff(LexPtr) && LexerStarted(LexPtr))
	{
		bstring Result = NULL;

		LexPtr->OwnItem = false;
		Result = LexPtr->Item;

		return Result;
	}

	return NULL;
}

////////////////////////////////////////////////////////////
/// Check if the lexer began to read a file
////////////////////////////////////////////////////////////
bool LexerStarted(const struct Lexer * LexPtr)
{
	return (LexPtr && LexPtr->Started);
}

////////////////////////////////////////////////////////////
/// Check if the lexer finished to read a file
////////////////////////////////////////////////////////////
bool LexerOff(const struct Lexer * LexPtr)
{
	return (LexPtr && LexPtr->Off);
}

////////////////////////////////////////////////////////////
///	Reads as characters as possible belonging to Charset
////////////////////////////////////////////////////////////
void LexerNext(struct Lexer * LexPtr, const char * Charset)
{
	if (LexPtr != NULL && Charset != NULL)
	{
		LexerItemCreate(LexPtr);
		LexerLookahead(LexPtr);

		while (LexPtr->Current != EOF && strchr(Charset, LexPtr->Current))
		{
			LexerAccept(LexPtr);
		}

		LexPtr->Started = true;

		LexPtr->Off = (LexPtr->Current == EOF && blength(LexPtr->Item) == 0);
	}
}

////////////////////////////////////////////////////////////
///	Reads as many characters as possible not belonging to Charset
////////////////////////////////////////////////////////////
void LexerNextTo(struct Lexer * LexPtr, const char * Charset)
{
	if (LexPtr != NULL && Charset != NULL)
	{
		LexerItemCreate(LexPtr);
		LexerLookahead(LexPtr);

		while (LexPtr->Current != EOF && !strchr(Charset, LexPtr->Current))
		{
			LexerAccept(LexPtr);
		}

		LexPtr->Started = true;

		LexPtr->Off = (LexPtr->Current == EOF && blength(LexPtr->Item) == 0);
	}
}

////////////////////////////////////////////////////////////
///	Reads one character belonging to Charset
////////////////////////////////////////////////////////////
void LexerNextChar(struct Lexer * LexPtr, const char * Charset)
{
	if (LexPtr != NULL && Charset != NULL)
	{
		LexerItemCreate(LexPtr);
		LexerLookahead(LexPtr);

		if (LexPtr->Current != EOF && strchr(Charset, LexPtr->Current))
		{
			bconchar(LexPtr->Item, LexPtr->Current);
			LexPtr->HasCurrent = false;
		}

		LexPtr->Started = true;

		LexPtr->Off = (LexPtr->Current == EOF && blength(LexPtr->Item) == 0);
	}
}

////////////////////////////////////////////////////////////
/// Skip until the end of line
////////////////////////////////////////////////////////////
uint32 LexerNextLine(struct Lexer * LexPtr)
{
	uint32 Result = LEXER_EOF;

	// Skip separators
	if (!LexerOff(LexPtr))
	{
		LexerSkip(LexPtr, LEXER_SEPARATOR);
	}

	// Skip the garbage
	if (!LexerOff(LexPtr))
	{
		LexerNextTo(LexPtr, "\n");

		if (!LexerOff(LexPtr))
		{
			// Garbage found
			if (blength(LexerItemGet(LexPtr)) > 0)
			{
				Result = LEXER_ERROR;
			}

			bdestroy(LexerItemGet(LexPtr));
		}
	}

	if (!LexerOff(LexPtr))
	{
		LexerNextChar(LexPtr, "\n");

		if (!LexerOff(LexPtr))
		{
			if (blength(LexerItemGet(LexPtr)) > 0 && Result != LEXER_ERROR)
			{
				// '\n' found
				Result = LEXER_OK;
			}

			bdestroy(LexerItemGet(LexPtr));
		}
	}

	return Result;
}

////////////////////////////////////////////////////////////
///	Reads as many characters as possible belonging to
/// Charset (the read characters are lost)
////////////////////////////////////////////////////////////
void LexerSkip(struct Lexer * LexPtr, const char * Charset)
{
	LexerNext(LexPtr, Charset);
	LexerItemCreate(LexPtr);
}

////////////////////////////////////////////////////////////
///	Reads as many characters as possible not belonging to
/// Charset (the read characters are lost)
////////////////////////////////////////////////////////////
void LexerSkipTo(struct Lexer * LexPtr, const char * Charset)
{
	LexerNextTo(LexPtr, Charset);
	LexerItemCreate(LexPtr);
}
