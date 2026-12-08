#pragma once

#include "BaseObject.h"

namespace Engine
{

	class Timer final : public BaseObject
	{
	public:
		Timer(void);
		~Timer() override;
		static unique_ptr<Timer>	Create(void);
		HRESULT						Initialize(void);
		void						Update(void);
		_float						GetTimeDelta(void) const { return timeDelta; }

	private:
		LARGE_INTEGER				frameTime = {};
		LARGE_INTEGER				fixTime = {};
		LARGE_INTEGER				lastTime = {};
		LARGE_INTEGER				cpuTick = {};
		_float						timeDelta = {};
	};

}
