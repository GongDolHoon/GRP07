#include "TimeManager.h"

TimeManager::TimeManager(void)
	: _frequency{}
	, _prevCounter{}
	, _deltaTime(0.f)
	, _frameCount(0)
	, _framePerSeconds(0)
	, _frameTime(0.f)
{
	QueryPerformanceFrequency(&_frequency);
	QueryPerformanceCounter(&_prevCounter);
}

void TimeManager::Update(void)
{
	LARGE_INTEGER current;
	QueryPerformanceCounter(&current);
	_deltaTime = static_cast<float>(current.QuadPart - _prevCounter.QuadPart) / static_cast<float>(_frequency.QuadPart);
	_prevCounter = current;

	_frameCount++;
	_frameTime += _deltaTime;

	if (_frameTime >= 1.f)
	{
		_framePerSeconds = static_cast<size_t>(_frameCount / _frameTime);
		_frameTime = 0.f;
		_frameCount = 0;
	}
}
