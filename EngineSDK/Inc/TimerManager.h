#pragma once

#include "BaseObject.h"
#include "Timer.h"

namespace Engine
{

	class TimerManager final : public BaseObject
	{
	public:
		TimerManager(void);

	public:
		_float									GetTimeDelta(const _wstring& strTimerTag);
	
	public:
		HRESULT									AddTimer(const _wstring& strTimerTag);
		void									UpdateTimeDelta(const _wstring& strTimerTag);


	private:
		map<const _wstring, unique_ptr<Timer>>	mapTimer;

	private:
		class Timer*							FindTimer(const _wstring& strTimerTag);


	public:
		static unique_ptr<TimerManager>			Create();
		~TimerManager() override;
	};

}