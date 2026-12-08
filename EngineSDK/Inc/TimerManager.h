#pragma once

#include "BaseObject.h"
#include "Timer.h"

namespace Engine
{

	class TimerManager final : public BaseObject
	{
	public:
		TimerManager(void);
		~TimerManager() override;
		static unique_ptr<TimerManager>			Create();
		HRESULT									AddTimer(const _wstring& strTimerTag);
		void									UpdateTimeDelta(const _wstring& strTimerTag);
		_float									GetTimeDelta(const _wstring& strTimerTag);

	private:
		class Timer*							FindTimer(const _wstring& strTimerTag);
		map<const _wstring, unique_ptr<Timer>>	mapTimer;
	};

}
