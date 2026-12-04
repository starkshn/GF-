#pragma once

#include "BaseObject.h"

namespace Engine
{

class Timer final : public BaseObject
{
private:
	Timer(void);
	virtual ~Timer(void) = default;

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
	static Timer* Create(void);
	virtual void Free(void) override;

};

}