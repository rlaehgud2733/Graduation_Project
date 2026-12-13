/* INCLUDES */
/* Basic */
#include "../System.h"
#include <windows.h>

/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* Time */
#include <90. Modules/50. Time_/70. Sources/90. Environment/_.h>


TIME_BEGIN
/* CYCLES */
void System::Initialize()
{
    LARGE_INTEGER frequency;
    ASSERT(QueryPerformanceFrequency(&frequency));
    _tickSeconds = 1. / frequency.QuadPart;

    _previousTicks = GetTicks();
}
void System::Update()
{
    int64 ticks = GetTicks();

    _delta = static_cast<double>(ticks - _previousTicks) * _tickSeconds;
#ifdef VERITAS_DEBUG
    constexpr double minDelta = 1. / 60;
    if (_delta > minDelta)
        _delta = minDelta;
#endif

    _previousTicks = ticks;
    ++_frameSum;
    _secondSum += _delta;

	constexpr double renewSeconds = 1.;
    if (_secondSum >= renewSeconds)
    {
        _fps = static_cast<int32>(_frameSum / _secondSum);
        _frameSum = 0;
        _secondSum = 0;
    }
}


/* UTILITIES */
/* Frame */
int32 System::GetFPS() { return _fps; }
double System::GetDelta() { return _delta; }

/* Tick */
int64 System::GetTicks()
{
    LARGE_INTEGER ticks;
    ASSERT(QueryPerformanceCounter(&ticks));
    return ticks.QuadPart;
}


/* FIELDS */
/* Frame */
int32 System::_fps;
double System::_delta;
int32 System::_frameSum;
double System::_secondSum;

/* Tick */
int64 System::_previousTicks;
double System::_tickSeconds;
TIME_END