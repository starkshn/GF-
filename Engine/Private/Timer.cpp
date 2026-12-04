#include "Timer.h"

Timer::Timer(void)
	: timeDelta(0.f)
{
	ZeroMemory(&fixTime, sizeof(LARGE_INTEGER));
	ZeroMemory(&lastTime, sizeof(LARGE_INTEGER));
	ZeroMemory(&frameTime, sizeof(LARGE_INTEGER));
	ZeroMemory(&cpuTick, sizeof(LARGE_INTEGER));
}


HRESULT Timer::Ready_Timer(void)
{
	QueryPerformanceCounter(&frameTime);			// 1077
	QueryPerformanceCounter(&lastTime);			// 1085
	QueryPerformanceCounter(&fixTime);			// 1090

	QueryPerformanceFrequency(&cpuTick);

	return S_OK;
}

void Engine::Timer::Update_Timer(void)
{
	QueryPerformanceCounter(&frameTime);			// 1500

	if (frameTime.QuadPart - fixTime.QuadPart >= cpuTick.QuadPart)
	{
		QueryPerformanceFrequency(&cpuTick);
		fixTime = frameTime;
	}

	timeDelta = (frameTime.QuadPart - lastTime.QuadPart) / (_float)cpuTick.QuadPart;
	lastTime = frameTime;
}

unique_ptr<Engine::Timer> Engine::Timer::Create(void)
{
	auto pInstance = make_unique<Timer>();

	if (FAILED(pInstance->Ready_Timer()))
	{
		SHOW_ERROR_MESSAGE("Failed To Created : CTimer");
		return nullptr;
	}
	return pInstance;
}

Engine::Timer::~Timer()
{
}

