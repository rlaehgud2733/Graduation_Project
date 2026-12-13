/* INCLUDES */
/* Basic */
#include "DepthStencilView.h"
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DX11
#include <d3d11.h>

/* Assertion */
#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>
#include <90. Modules/60. Platform_/70. Sources/60. Raws/60. Win/80. Assertion/_.h>

/* Device */
#include <60. Raws/60. DX/50. 11/70. Device/Device.h>


GRAPHICS_BEGIN
/* CYCLES */
DepthStencilView::DepthStencilView(const DepthStencilViewDesc& d)
{
	if (!d._Target)
	{
		ASSERT_DEBUG(false);
		return;
	}

	ID3D11DepthStencilView* raw = nullptr;
	ASSERT_WIN(GRAPHICS::Device::Get()->CreateDepthStencilView(const_cast<ID3D11Resource*>(d._Target.Get()), nullptr, &raw));
	_raw = raw;
}
GRAPHICS_END
#endif