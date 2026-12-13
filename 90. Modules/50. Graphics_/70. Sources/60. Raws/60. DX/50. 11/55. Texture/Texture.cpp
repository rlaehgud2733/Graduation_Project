/* INCLUDES */
/* Basic */
#include "Texture.h"
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DX11
#include <windows.h>
#include <d3d11.h>
#include <90. Modules/60. Platform_/70. Sources/60. Raws/60. Win/80. Assertion/_.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>


GRAPHICS_BEGIN
/* CYCLES */
Texture::Texture(const TextureDesc& t)
{
	D3D11_TEXTURE2D_DESC rawT{};
	rawT.Width = t._Width;
	rawT.Height = t._Height;
	rawT.MipLevels = 1;
	rawT.ArraySize = 1;
	rawT.Format = t._Format;
	rawT.SampleDesc.Count = 1;
	rawT.BindFlags = t._Flags;

	ID3D11Texture2D* raw = nullptr;
	ASSERT_WIN(GRAPHICS::Device::Get()->CreateTexture2D(&rawT, nullptr, &raw));
	_raw = raw;
}
GRAPHICS_END
#endif