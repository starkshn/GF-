#include "..\Public\TimerManager.h"
#include "Timer.h"

TimerManager::TimerManager(void)
{

}

_float TimerManager::GetTimeDelta(const _wstring& strTimerTag)
{
	Timer*		pInstance = FindTimer(strTimerTag);
	if (nullptr == pInstance)
		return 0.f;

	return pInstance->Get_TimeDelta();
}



HRESULT TimerManager::AddTimer(const _wstring& strTimerTag)
{
	if (nullptr != FindTimer(strTimerTag))
		return E_FAIL;

	auto pTimer = Timer::Create();
	if (nullptr == pTimer)
		return E_FAIL;

	mapTimer.emplace(strTimerTag, move(pTimer));

	return S_OK;
}

void TimerManager::UpdateTimeDelta(const _wstring& strTimerTag)
{
	Timer*		pInstance = FindTimer(strTimerTag);
	if (nullptr == pInstance)
		return;

	pInstance->Update_Timer();
}


Timer* TimerManager::FindTimer(const _wstring& strTimerTag)
{
	auto	iter = mapTimer.find(strTimerTag);

	if (iter == mapTimer.end())
		return nullptr;

	return iter->second.get();
}

unique_ptr<TimerManager> TimerManager::Create()
{
	return make_unique<TimerManager>();
}

TimerManager::~TimerManager()
{

	for (auto& Pair : mapTimer)
		ResetRef(Pair.second);
	mapTimer.clear();
}
