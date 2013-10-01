#ifndef MYSQL_H
#define MYSQL_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

#ifdef inline
#	undef inline
#endif

#ifdef __func__
#	undef __func__
#endif

#include <my_global.h>		///< MySQL includes
#include <mysql.h>

#endif // MYSQL_H
