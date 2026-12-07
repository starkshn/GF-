#pragma once
#include "EngineDefines.h"

namespace Engine
{
	class ENGINE_API BaseObject
	{
	protected:
		BaseObject() = default;

	public:
		virtual ~BaseObject() = default;
	};
}
