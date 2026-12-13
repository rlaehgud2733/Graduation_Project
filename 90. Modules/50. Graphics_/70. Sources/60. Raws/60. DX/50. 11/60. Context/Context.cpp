/* INCLUDES */
/* Basic */
#include "Context.h"
#include <90. Environment/_.h>

#ifdef VERITAS_DX11
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Device */
#include <60. Raws/60. DX/50. 11/70. Device/Device.h>


GRAPHICS_BEGIN
/* CYCLES */
void Context::Initialize()
{
	Device::Get()->GetImmediateContext(&_raw);
	ASSERT_DEBUG(_raw);
}
void Context::Shutdown()
{
	_raw->Release();
}


/* UTILITIES */
ID3D11DeviceContext* Context::Get() { return _raw; }


/* FIELDS */
ID3D11DeviceContext* Context::_raw;
GRAPHICS_END
#endif