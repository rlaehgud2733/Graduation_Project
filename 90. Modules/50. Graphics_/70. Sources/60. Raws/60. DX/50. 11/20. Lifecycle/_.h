/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>

#ifdef VERITAS_DX11
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>


GRAPHICS_BEGIN
/* FUNCTIONS */
inline void Initialize_DX11()
{
	Device::Initialize();
	Context::Initialize();
}
inline void Shutdown_DX11()
{
	Context::Shutdown();
	Device::Shutdown();
}
GRAPHICS_END
#endif