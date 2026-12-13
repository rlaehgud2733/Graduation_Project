/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DXGI
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/40. GI/70. Factory/Factory.h>


GRAPHICS_BEGIN
/* FUNCTIONS */
inline void Initialize_DXGI()
{
	Factory::Initialize();
}
inline void Shutdown_DXGI()
{
	Factory::Shutdown();
}
GRAPHICS_END
#endif