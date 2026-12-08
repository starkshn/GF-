#pragma once
#include "EngineDefines.h"

namespace Engine
{
	class ENGINE_API BaseObject
	{
	public:
		virtual ~BaseObject() = default;

	protected:
		BaseObject() = default;
	};
}
