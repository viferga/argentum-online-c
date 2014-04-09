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

#include <Gui/Console.h>
#include <Gui/TextBox.h>
#include <Graphics/TextureRender.h>
#include <Graphics/Font.h>
#include <System/IOHelper.h>
#include <System/Memory/General.h>

////////////////////////////////////////////////////////////
// Create a console
////////////////////////////////////////////////////////////
struct GuiWidget * GuiConsoleCreate(int32 X, int32 Y, uint32 Width, uint32 Height, uint32 FontSize)
{
	struct GuiWidget * Widget;

	// Create
	Widget = GuiWidgetCreate(GUI_WIDGET_CONSOLE, X, Y, FontSize, NULL);

	if (Widget)
	{
		// Set the rect
		uint32 LineHeight = (Widget->FontSize + 2);
		uint32 ExtraFontSize = Width % FontSize;
		uint32 ExtraLineSize = Height % LineHeight;

		if (ExtraFontSize > 0)
		{
			Width += (FontSize - ExtraFontSize);
			Widget->Length = (Width / FontSize) + 1;
		}
		else
		{
			Widget->Length = (Width / FontSize);
		}

		if (ExtraLineSize > 0)
		{
			Height += (LineHeight - ExtraLineSize);
		}

		Widget->Width = Width;
		Widget->Height = Height;

		// Set the attributtes
		QueueFixedClear(Widget->Attributes.Console.Queue);
		Widget->Attributes.Console.LineCount = Widget->Attributes.Console.LineStart = 0;

		return Widget;
	}

	return NULL;
}



////////////////////////////////////////////////////////////
// Add a line of text
////////////////////////////////////////////////////////////
void GuiConsoleAddLine(struct GuiWidget * Widget, char * Line)
{
	struct GuiConsole * Console = &Widget->Attributes.Console;
	
	


/*
	
	char * Aux1, * Aux2;
	uint8 Iterator = 0;
	Aux1 = Console->Buffer[Iterator];
	Console->Buffer[Iterator] = Line;
	while (( Console->Buffer[Iterator] != NULLCHAR) && ((Iterator) < GUI_CONSOLE_LINE_SIZE )) 
	{	
		Iterator++;	
		Aux2 = Console->Buffer[Iterator];
		Console->Buffer[Iterator] = Aux1;
		Aux1 = Aux2;
	}*/
}

////////////////////////////////////////////////////////////
// Render a Console
////////////////////////////////////////////////////////////
void GuiConsoleRender(struct GuiWidget * Form, struct GuiWidget * Widget, struct Color4ub * BackgroundColor, struct Color4ub * FontColor)
{
	/*
	uint32 Rise;
	uint8 Line;
	struct GuiConsole * Console = &Widget->Attributes.Console;
	TextureRenderGrhColorRepeat(GUI_CONSOLE_BACKGROUND,Form->X + Widget->X,
									Form->Y + Widget->Y,Form->X + Widget->X + Widget->Width,
									Form->Y + Widget->Y + Widget->Height,BackgroundColor);

	Rise = Widget->FontSize + 1 ;
	for (Line = 0; Line < Console->ShowedLines; Line++)
	{
		FontRenderTextColor((float)(Widget->X + Form->X + 1),
							(float)(Widget->Y + Form->Y + Widget->Height - Rise),
							Console->Buffer[Line], FontColor);
		Rise = Rise +  (Widget->FontSize + 1) ;
	}
*/
}
