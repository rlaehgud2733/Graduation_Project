/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Basic */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DXGI
#include <windows.h>

/* DX */
#include <d3d11.h>
#include <dxgi.h>

/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Obj */
#include <90. Modules/50. Graphics_/70. Sources/80. Obj/Obj.h>


GRAPHICS_BEGIN
/* TYPES */
struct SwapChainDesc
{
	HWND _HWnd;
};

class SwapChain : public Obj
{
public:
	/* CYCLES */
	GRAPHICS_API SwapChain(const SwapChainDesc& s);


	/* UTILITIES */
	SMART_PTRS::WeakPtr<ID3D11Texture2D> GetBackBuffer() const { return _backBuffer; }
	SMART_PTRS::WeakPtr<IDXGISwapChain> Get() const { return _raw; }


private:
	/* FIELDS */
	SMART_PTRS::UniquePtr<ID3D11Texture2D, ALLOCATION::ReleaseDeleter> _backBuffer;
	SMART_PTRS::UniquePtr<IDXGISwapChain, ALLOCATION::ReleaseDeleter> _raw;
};
GRAPHICS_END
#endif