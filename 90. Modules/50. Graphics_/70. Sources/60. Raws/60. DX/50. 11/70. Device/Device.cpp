/* INCLUDES */
/* Basic */
#include "Device.h"
#include <90. Environment/_.h>

#ifdef VERITAS_DX11
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Array.h>

/* SmartPtrs*/
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Platform */
#include <90. Modules/60. Platform_/70. Sources/60. Raws/60. Win/80. Assertion/_.h>


GRAPHICS_BEGIN
/* CYCLES */
void Device::Initialize()
{
	constexpr DATA_STRUCTURES::Array levels
	{
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0
	};

	ASSERT_WIN(D3D11CreateDevice
	(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		levels.data(),
		static_cast<UINT>(levels.size()),
		D3D11_SDK_VERSION,
		&_raw,
		nullptr,
		nullptr
	));
}
void Device::Shutdown()
{
	_raw->Release();
}


/* UTILITIES */
ID3D11Device* Device::Get() { return _raw; }


/* FIELDS */
ID3D11Device* Device::_raw;
GRAPHICS_END
#endif