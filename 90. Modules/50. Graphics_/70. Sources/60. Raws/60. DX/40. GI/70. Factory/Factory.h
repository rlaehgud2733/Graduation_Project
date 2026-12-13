/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Basic */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DXGI
#include <dxgi.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>


GRAPHICS_BEGIN
/* TYPES */
class Factory
{
public:
	/* CYCLES */
	GRAPHICS_API static void Initialize();
	GRAPHICS_API static void Shutdown();


	/* UTILITIES */
	GRAPHICS_API static IDXGIFactory* Get();


private:
	/* FIELDS */
	static IDXGIFactory* _raw;
};
GRAPHICS_END
#endif