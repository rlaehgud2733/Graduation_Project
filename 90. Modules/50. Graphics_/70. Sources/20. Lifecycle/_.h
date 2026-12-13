/* PRAMGAS */
#pragma once


/* INCLUDES */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#include <90. Modules/50. Graphics_/70. Sources/30. Registry/Registry.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/50. Abstraction/Lifecycle.h>


GRAPHICS_BEGIN
/* FUNCTIONS */
inline void Initialize()
{
	Initialize_Raws();
}
inline void Shutdown()
{
	Registry::Shutdown();
	Shutdown_Raws();
}
GRAPHICS_END