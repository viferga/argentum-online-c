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

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <MetaFunctor.h>
#include <Functor.h>
#include <MetaData/General.h>

////////////////////////////////////////////////////////////
// Methods
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
/// Register float array into metadata system
////////////////////////////////////////////////////////////
void MetaFunctorRegister()
{
	// Get metadata manager instance
	MetadataManagerType MetaManager = MetadataManagerGlobalInstance();

#if 0
	// Create a void parameter list without return
	MetadataParameterListType ParameterList = MetaManager->ParameterListCreate(("return", METADATA_PARAMETER_TYPE_NULL));

	// Bind float array into a meta value
	MetaManager->FunctionBind("my_void_func", ParameterList, (void *)&VoidFuncWithoutArgs);

	// Create a new parameter list, with integer return and arguments
	ParameterList = MetaManager->ParameterListCreate(("return", METADATA_PARAMETER_TYPE_VALUE), ("First", METADATA_PARAMETER_TYPE_VALUE), ("Second", METADATA_PARAMETER_TYPE_VALUE));

	// Create a meta float array at runtime
	MetaManager->FunctionBind("my_integer_func", ParameterList, (void *)&IntegerFuncWithArgs);
#endif
}
