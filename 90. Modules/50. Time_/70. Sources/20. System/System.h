/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/50. Time_/70. Sources/90. Environment/_.h>


TIME_BEGIN
/* TYPES */
class System
{
public:
	/* CYCLES */
	TIME_API static void Initialize();
	TIME_API static void Update();


	/* UTILITIES */
	/* Frame */
	TIME_API static int32 GetFPS();
	TIME_API static double GetDelta();
	
	/* Tick */
	TIME_API static int64 GetTicks();


private:
	/* FIELDS */
	/* Frame */
	static int32 _fps;
	static double _delta;
	static int32 _frameSum;
	static double _secondSum;

	/* Tick */
	static int64 _previousTicks;
	static double _tickSeconds;
};
TIME_END