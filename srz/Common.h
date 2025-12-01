#pragma once

#ifndef SOFT_RASTER_ZERO_COMMON_H
#define SOFT_RASTER_ZERO_COMMON_H

#include <cstdint>

namespace srz
{
	using u32 = uint32_t;
	using i32 = int32_t;
	using u8 = uint8_t;

	struct Color
	{
		u8 red;
		u8 green;
		u8 blue;
		u8 alpha;
	};


	inline u32 PackColorRGBA(srz::Color c)
	{
		return  (static_cast<u32>(c.red) << 24) |
				(static_cast<u32>(c.green) << 16) |
				(static_cast<u32>(c.blue) << 8) |
				static_cast<u32>(c.alpha);
	}

	constexpr srz::Color BLACK = { 0, 0, 0, 255 };
	constexpr srz::Color RED = { 255, 0, 0, 255 };
	constexpr srz::Color GREEN = { 0, 255, 0, 255 };
	constexpr srz::Color BLUE = { 0, 0, 255, 255 };
	constexpr srz::Color WHITE = { 255, 255, 255, 255 };

};



#endif // !SOFT_RASTER_ZERO_COMMON_H
