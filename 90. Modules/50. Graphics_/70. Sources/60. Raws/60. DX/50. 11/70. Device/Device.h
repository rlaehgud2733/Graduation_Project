/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DX11
#include <d3d11.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>


GRAPHICS_BEGIN
/* TYPES */
class Device
{
public:
	/* CYCLES */
	GRAPHICS_API static void Initialize();
	GRAPHICS_API static void Shutdown();


	/* UTILITIES */
	GRAPHICS_API static ID3D11Device* Get();


private:
	/* FIELDS */
	static ID3D11Device* _raw;
};
GRAPHICS_END
#endif