/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


#ifdef ENGINE_DX11
/* PRAGAMS */
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "d3d11.lib")
#ifdef VERITAS_DEBUG
#pragma comment(lib, VERITAS_DIR "70. OmniEngine/70. Engine/80. Externals/DirectXTexs_/DirectXTex_Debug.lib")
#else
#pragma comment(lib, VERITAS_DIR "70. OmniEngine/70. Engine/80. Externals/DirectXTexs_/DirectXTex_Release.lib")
#endif 


/* INCLUDES */
#include <d3dcompiler.h>
#include <d3d11.h>
#include <d3d11shader.h>
#include <70. OmniEngine/70. Engine/80. Externals/DirectXTexs_/DirectXTex.h>


/* TYPES */
ENGINE_BEGIN
using RawGraphicsDevice = ID3D11Device;
using RawCommandBuffer = ID3D11DeviceContext;
using RawCommandQueue = ID3D11DeviceContext;
using RawSwapChain = IDXGISwapChain;
ENGINE_END
#endif