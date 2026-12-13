/* INCLUDES */
/* Basic */
#include "Factory.h"
#include <90. Environment/_.h>
#ifdef VERITAS_DXGI
#include <dxgi.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>

/* SmartPtrs*/
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Platform */
#include <90. Modules/60. Platform_/70. Sources/60. Raws/60. Win/80. Assertion/_.h>


GRAPHICS_BEGIN
/* CYCLES */
void Factory::Initialize()
{
    ASSERT_WIN(CreateDXGIFactory(__uuidof(IDXGIFactory), reinterpret_cast<void**>(&_raw)));
}
void Factory::Shutdown()
{
    _raw->Release();
}


/* UTILITIES */
IDXGIFactory* Factory::Get() { return _raw; }


/* FIELDS */
IDXGIFactory* Factory::_raw;
GRAPHICS_END
#endif