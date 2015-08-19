/////////////////////////////////////////////////////////////////////////////
//  Argentum Online C by Parra Studios
//
//  A cross-platform mmorpg which keeps the original essence of
//  Argentum Online created by Pablo Ignacio Marquez (Gulfas Morgolock),
//  as combats, magics, guilds, although it has new implementations such as
//  3D graphics engine, new gameplay, and a better performance, among others.
//
//  Copyright (C) 2009-2015 Vicente Ferrer Garcia (Parra) - vic798@gmail.com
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

#ifndef PREPROCESSOR_COMPARISON_H
#define PREPROCESSOR_COMPARISON_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Preprocessor/If.h>
#include <Preprocessor/Detection.h>
#include <Preprocessor/Concatenation.h>
#include <Preprocessor/Bit.h>
#include <Preprocessor/Empty.h>

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////
#define PREPROCESSOR_COMPARE_IMPL(Left, Right) \
	PREPROCESSOR_DETECT_PARENTHESIS \
	( \
		PREPROCESSOR_COMPARE_ ## Left (PREPROCESSOR_COMPARE_ ## Right) (()) \
	)

#define PREPROCESSOR_NOT_EQUAL(Left, Right) \
	PREPROCESSOR_IF_IMPL( \
		PREPROCESSOR_BIT_AND(PREPROCESSOR_DETECT_COMPARABLE(Left))(PREPROCESSOR_DETECT_COMPARABLE(Right)), \
		PREPROCESSOR_COMPARE_IMPL, \
		1 PREPROCESSOR_EMPTY_EXPANSION_VARIDIC \
	)(Left, Right)


#define PREPROCESSOR_EQUAL(Left, Right) \
	PREPROCESSOR_COMPL(PREPROCESSOR_NOT_EQUAL(Left, Right))

#endif // PREPROCESSOR_COMPARISON_H
