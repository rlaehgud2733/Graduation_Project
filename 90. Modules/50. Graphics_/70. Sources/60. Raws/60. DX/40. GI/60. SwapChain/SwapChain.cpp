/* INCLUDES */
/* Basic */
#include "SwapChain.h"
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DXGI
#include <windows.h>
#include <dxgi.h>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* Platform */
#include <90. Modules/60. Platform_/70. Sources/60. Raws/60. Win/80. Assertion/_.h>

/* DX */
#include <60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <60. Raws/60. DX/40. GI/70. Factory/Factory.h>


GRAPHICS_BEGIN
/* CYCLES */
SwapChain::SwapChain(const SwapChainDesc& s)
{
    if (!IsWindow(s._HWnd))
    {
        ASSERT_DEBUG(false);
        return;
    }

    DXGI_SWAP_CHAIN_DESC rawS{};
    rawS.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    rawS.SampleDesc.Count = 1;
    rawS.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    rawS.BufferCount = 2;
    rawS.OutputWindow = s._HWnd;
    rawS.Windowed = true;
    rawS.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    /* TODO: FLIP을 쓸때랑 안쓸때랑 성능 비교. */

    IDXGISwapChain* raw = nullptr;
    ASSERT_WIN(Factory::Get()->CreateSwapChain(Device::Get(), &rawS, &raw));
    _raw = raw;
    
    ID3D11Texture2D* backBuffer = nullptr;
    ASSERT_WIN(_raw->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&backBuffer)));
    _backBuffer = backBuffer;
}
GRAPHICS_END
#endif