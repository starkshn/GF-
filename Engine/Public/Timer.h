#pragma once

#include "BaseObject.h"

namespace Engine
{

class Timer final : public BaseObject
{
public:
	Timer(void);

public:
	_float	Get_TimeDelta(void) const { return timeDelta; }

public:
	HRESULT	Ready_Timer(void);
	void	Update_Timer(void);

private:
	LARGE_INTEGER			frameTime = {};
	LARGE_INTEGER			fixTime = {};
	LARGE_INTEGER			lastTime = {};
	LARGE_INTEGER			cpuTick = {};

private:
	_float					timeDelta = {};

public:
	static unique_ptr<Timer> Create(void);
	~Timer() override;

};

}