/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DX11
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/20. Lifecycle/_.h>
#endif
#ifdef VERITAS_DXGI
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/40. GI/20. Lifecycle/_.h>
#endif


GRAPHICS_BEGIN
/* FUNCTIONS */
inline void Initialize_Raws()
{
#ifdef VERITAS_DX11
	Initialize_DX11();
#endif
#ifdef VERITAS_DXGI
	Initialize_DXGI();
#endif
}
inline void Shutdown_Raws()
{
#ifdef VERITAS_DXGI
	Shutdown_DXGI();
#endif
#ifdef VERITAS_DX11
	Shutdown_DX11();
#endif
}
GRAPHICS_END