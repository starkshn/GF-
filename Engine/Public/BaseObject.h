#pragma once

#include "EngineDefines.h"

/* 1. 레퍼런스 카운트를 관리한다. */
/* 1-1. 레퍼런스 카운트를 증가한다. AddRef */
/* 1-2. 레퍼런스 카운트를 감소한다. or 삭제한다. Release */

namespace Engine
{

class ENGINE_API BaseObject abstract
{
protected:
	BaseObject();
	virtual ~BaseObject() = default;

public:
	_uint			AddRef();
	_uint			Release();

private:
	_uint			refCnt = { 0 };

public:
	virtual void Free();

};

}