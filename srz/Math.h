#pragma once
#ifndef SRZ_MATH_H
#define SRZ_MATH_H

#include "Common.h"
#include "glm/glm.hpp"

namespace srz
{
	struct IPoint
	{
		i32 x;
		i32 y;

	};

	static srz::IPoint FromGlm(glm::ivec2 vec)
	{
		return srz::IPoint{ vec.x, vec.y };
	}


}


#endif // !SRZ_MATH_H
