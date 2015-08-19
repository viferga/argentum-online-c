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

#ifndef PREPROCESSOR_COMPLEMENT_H
#define PREPROCESSOR_COMPLEMENT_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Platform.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define PREPROCESSOR_COMPL_IMPL_0 1
#define PREPROCESSOR_COMPL_IMPL_1 0

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////
#if COMPILER_TYPE == COMPILER_MSVC

#	define PREPROCESSOR_COMPL_IMPL_EXPAND(Expr) Expr

#	define PREPROCESSOR_COMPL_IMPL(Expr) PREPROCESSOR_COMPL_IMPL_EXPAND(PREPROCESSOR_COMPL_IMPL_ ## Expr)

#else

#	define PREPROCESSOR_COMPL_IMPL(Expr) PREPROCESSOR_COMPL_IMPL_ ## Expr

#endif

#if COMPILER_TYPE == COMPILER_MWERKS

#	define PREPROCESSOR_COMPL_TOKEN(Expr) PREPROCESSOR_COMPL_IMPL ## Expr

#	define PREPROCESSOR_COMPL(Expr) PREPROCESSOR_COMPL_TOKEN((Expr))

#else

#	define PREPROCESSOR_COMPL(Expr) PREPROCESSOR_COMPL_IMPL(Expr)

#endif

#endif // PREPROCESSOR_COMPLEMENT_H
