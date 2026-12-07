#pragma once

#include "BaseObject.h"

namespace Engine
{

	class Timer final : public BaseObject
	{
	public:
		Timer(void);

	public:
		_float						GetTimeDelta(void) const { return timeDelta; }

	public:
		HRESULT						Initialize(void);
		void						Update(void);

	private:
		LARGE_INTEGER				frameTime = {};
		LARGE_INTEGER				fixTime = {};
		LARGE_INTEGER				lastTime = {};
		LARGE_INTEGER				cpuTick = {};

	private:
		_float						timeDelta = {};

	public:
		static unique_ptr<Timer>	Create(void);
		~Timer() override;

	};

}