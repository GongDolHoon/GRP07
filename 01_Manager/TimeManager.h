#pragma once

#include <Windows.h>

class TimeManager
{
public:
	TimeManager(void);
	~TimeManager(void) = default;

public:
	void Update(void);
	inline float GetDeltaTime(void) const { return _deltaTime; }
	inline size_t GetFPS(void) const { return _framePerSeconds; }

private:
	LARGE_INTEGER _frequency;
	LARGE_INTEGER _prevCounter;
	float _deltaTime;

	size_t _frameCount;
	size_t _framePerSeconds;
	float _frameTime;
};