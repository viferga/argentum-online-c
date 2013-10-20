#ifndef GAME_WEATHER_H
#define GAME_WEATHER_H

////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Types.h>

////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////
#define WEATHER_TYPE_INDOORS	0x01 << 0x00 ///< Disables weather
#define WEATHER_TYPE_SUNNY		0x01 << 0x01 ///< Sunny
#define WEATHER_TYPE_CLOUDY		0x01 << 0x02 ///< Cloudy
#define WEATHER_TYPE_RAINY		0x01 << 0x03 ///< Rainy
#define WEATHER_TYPE_STORMY		0x01 << 0x04 ///< Stormy
#define WEATHER_TYPE_WINDY		0x01 << 0x05 ///< Windy
#define WEATHER_TYPE_SNOWY		0x01 << 0x06 ///< Snowy
#define WEATHER_TYPE_FOGGY		0x01 << 0x07 ///< Foggy
#define WEATHER_TYPE_CUSTOM		0x01 << 0x08 ///< Custom weather

// todo

#endif // GAME_WEATHER_H