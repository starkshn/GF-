#include "Base.h"

Engine::Base::Base()
{

}

/* _uint  : 증가한 결과물을 리턴한다. */
_uint Base::AddRef()
{
	return ++refCnt;
}

/* _uint  : 감소하기 전의 결과물을 리턴한다. */
_uint Base::Release()
{
	/* 삭제한다. */
	if (0 == refCnt)
	{
		Free();
		delete this;
		return 0;
	}
	/* 감소한다. */
	else
		return refCnt--;
}

void Base::Free()
{
}

