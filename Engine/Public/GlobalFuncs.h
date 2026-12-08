#pragma once
#include "EngineMacro.h"
#include <cmath>

ENGINE_API bool		AlmostEqual(float a, float b, float epsilon = 0.01f);
ENGINE_API float	G_CalNDCX(float fScreenPos, float fScreenMax);
ENGINE_API float	G_CalNDCY(float fScreenPos, float fScreenMax);
