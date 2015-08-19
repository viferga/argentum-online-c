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

#ifndef PREPROCESSOR_CONCATENATION_H
#define PREPROCESSOR_CONCATENATION_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Platform.h>
#include <Preprocessor/Recursion.h>

////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////
#if COMPILER_TYPE == COMPILER_MSVC

#	define PREPROCESSOR_CONCAT_IMPL_II(Token, Expr) Expr

#	define PREPROCESSOR_CONCAT_IMPL_I(Left, Right) PREPROCESSOR_CONCAT_IMPL_II(~, Left ## Right)

#	define PREPROCESSOR_CONCAT_IMPL(Left, Right) PREPROCESSOR_CONCAT_IMPL_I(Left, Right)

#else

#	define PREPROCESSOR_CONCAT_IMPL(Left, Right) Left ## Right

#endif

#if COMPILER_TYPE == COMPILER_MWERKS

#	define PREPROCESSOR_CONCAT_IMPL_TOKEN(Token) PREPROCESSOR_CONCAT_IMPL ## Token

#	define PREPROCESSOR_CONCAT(Left, Right) PREPROCESSOR_CONCAT_IMPL_TOKEN((Left, Right))

#else

#	define PREPROCESSOR_CONCAT(Left, Right) PREPROCESSOR_CONCAT_IMPL(Left, Right)

#endif

#if COMPILER_TYPE == COMPILER_MSVC

#	define PREPROCESSOR_CONCAT_VARIDIC_IMPL_II(Token, ...) __VA_ARGS__

#	define PREPROCESSOR_CONCAT_VARIDIC_IMPL_I(Left, ...) PREPROCESSOR_CONCAT_VARIDIC_IMPL_II(~, Left ## __VA_ARGS__)

#else

#	define PREPROCESSOR_CONCAT_VARIDIC_IMPL_I(Left, ...) Left ## __VA_ARGS__

#endif

#if COMPILER_TYPE == COMPILER_MWERKS

#	define PREPROCESSOR_CONCAT_VARIDIC_IMPL_TOKEN(Token) PREPROCESSOR_CONCAT_VARIDIC_IMPL_I ## Token

#	define PREPROCESSOR_CONCAT_VARIDIC_IMPL(Left, ...) PREPROCESSOR_CONCAT_VARIDIC_IMPL_TOKEN((Left, __VA_ARGS__))

#else

#	define PREPROCESSOR_CONCAT_VARIDIC_IMPL(Left, ...) PREPROCESSOR_CONCAT_VARIDIC_IMPL_I(Left, __VA_ARGS__)

#endif

#define PREPROCESSOR_CONCAT_VARIDIC(...) \
	PREPROCESSOR_RECURSION(PREPROCESSOR_CONCAT_VARIDIC_IMPL, __VA_ARGS__)

#endif // PREPROCESSOR_CONCATENATION_H
