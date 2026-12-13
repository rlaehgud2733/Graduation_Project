#pragma once

/* INCLUDES */
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Defines.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>


ENGINE_BEGIN
/* TYPES */
class Runner
{
	PLATFORM_ENTRY_FRIEND;

	Runner() = delete;
		

private:
	/* CYCLES */
	static bool initialize(HINSTANCE hInstance);
	static void update();
	static void shutdown();
};
ENGINE_END