#pragma once

#include "BaseObject.h"

namespace Engine
{

class TimerManager final : public BaseObject
{
private:
	TimerManager(void);
	virtual ~TimerManager(void) = default;

public:
	_float			GetTimeDelta(const _wstring& strTimerTag);
	
public:
	HRESULT			AddTimer(const _wstring& strTimerTag);
	void			UpdateTimeDelta(const _wstring& strTimerTag);


private:
	map<const _wstring, class Timer*>			mapTimer;

private:
	class Timer*		FindTimer(const _wstring& strTimerTag);


public:
	static TimerManager* Create();
	virtual void Free(void) override;
};

}