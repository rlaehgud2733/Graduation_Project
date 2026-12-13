#include <30. Systems/Rendering_/RenderingSystem.h>
#include <35. Lows/Graphics_/20. Resources_/RasterizerState_/RasterizerState.h>
#include <35. Lows/Graphics_/20. Resources_/SamplerState_/SamplerState.h>
#include <35. Lows/Graphics_/20. Resources_/BlendState_/BlendState.h>
#include <25. Objects/20. Level_/30. Camera/SceneCamera.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <90. Modules/60. Platform_/70. Sources/20. App/App.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/40. GI/60. SwapChain/SwapChain.h>
#include <90. Modules/50. Graphics_/70. Sources/30. Registry/Registry.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/50. RenderTargetView/RenderTargetView.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/55. Texture/Texture.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/50. DepthStencilView/DepthStencilView.h>

ENGINE_BEGIN
void RenderingSystem::initialize()
{
	/* TODO: Graphics VRAM 객체 중 누수 생긴거 잡기 */

	// ViewPort 생성
	{
		_viewport.TopLeftX = 0.f;
		_viewport.TopLeftY = 0.f;
		_viewport.Width = PLATFORM::App::Find("Main")->GetWidth();
		_viewport.Height = PLATFORM::App::Find("Main")->GetHeight();
		_viewport.MinDepth = 0.f;
		_viewport.MaxDepth = 1.f;
	}

	_resterizerState = SMART_PTRS::UniquePtr<RasterizerState>{ Val<OverloadTag> };

	_samplerState = SMART_PTRS::UniquePtr<SamplerState>{ Val<OverloadTag> };

	_blendState = SMART_PTRS::UniquePtr<BlendState>{ Val<OverloadTag> };


	VERITAS::UIEnvironment::Device = GRAPHICS::Device::Get();
	VERITAS::UIEnvironment::Context = GRAPHICS::Context::Get();
}

void RenderingSystem::RenderBegin()
{
	GRAPHICS::Context::Get()->ClearDepthStencilView(GRAPHICS::Registry::Find<GRAPHICS::DepthStencilView>("Main")->Get().Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1, 0);

	GRAPHICS::Context::Get()->ClearRenderTargetView(GRAPHICS::Registry::Find<GRAPHICS::RenderTargetView>("Main")->Get().Get(), (float*)(&_clear));

	GRAPHICS::Context::Get()->OMSetRenderTargets(1, GRAPHICS::Registry::Find<GRAPHICS::RenderTargetView>("Main")->Get().GetAddress(), nullptr/*GRAPHICS::Registry::Find<GRAPHICS::DepthStencilView>("Main")->Get().Get()*/);

	_resterizerState->Bind();

	_samplerState->Bind();

	_blendState->Bind();

	GRAPHICS::Context::Get()->RSSetViewports(1, &_viewport);
}

void RenderingSystem::RenderEnd()
{
	ERROR_IF_H_NOT(GRAPHICS::Registry::Find<GRAPHICS::SwapChain>("Main")->Get()->Present(0, 0));

}

void RenderingSystem::setResolution(int32 x, int32 y)
{
	// // 기존 RenderTargetView 해제
	// GRAPHICS::Registry::Unregister<GRAPHICS::RenderTargetView>("Main");
	// 
	// // SwapChain의 BackBuffer 크기 변경
	// ERROR_IF_H_NOT(
	// 	GRAPHICS::Registry::Find<GRAPHICS::SwapChain>("Main")->Get()->ResizeBuffers(
	// 		0,
	// 		static_cast<UINT>(x),
	// 		static_cast<UINT>(y),
	// 		DXGI_FORMAT_UNKNOWN,
	// 		0
	// 	)
	// );
	// 
	// // 새로운 BackBuffer에서 RenderTargetView 생성
	// {
	// 	GRAPHICS::Registry::Register<GRAPHICS::RenderTargetView>
	// 	(
	// 		"Main",
	// 		GRAPHICS::RenderTargetViewDesc
	// 		{
	// 			GRAPHICS::Registry::Find<GRAPHICS::SwapChain>("Main")->GetBackBuffer(),
	// 		}
	// 	);
	// 
	// }
	// 
	// // 기존 DepthStencil 해제
	// _depthStencilView->Release();
	// GRAPHICS::Registry::Find<GRAPHICS::Texture>("MainDepthStencilTarget")->Get().Get()->Release();
	// 
	// // 새로운 해상도의 DepthStencil 생성
	// {
	// 	D3D11_TEXTURE2D_DESC texDesc = {};
	// 	texDesc.Width = static_cast<UINT>(x);
	// 	texDesc.Height = static_cast<UINT>(y);
	// 	texDesc.MipLevels = 1;
	// 	texDesc.ArraySize = 1;
	// 	texDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	// 	texDesc.SampleDesc.Count = 1;
	// 	texDesc.SampleDesc.Quality = 0;
	// 	texDesc.Usage = D3D11_USAGE_DEFAULT;
	// 	texDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	// 
	// 	ERROR_IF_H_NOT(
	// 		GRAPHICS::Device::Get()->CreateTexture2D(
	// 			&texDesc,
	// 			nullptr,
	// 			&_depthStencilTexture
	// 		)
	// 	);
	// 
	// 	D3D11_DEPTH_STENCIL_VIEW_DESC desc = {};
	// 	desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	// 	desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	// 	desc.Texture2D.MipSlice = 0;
	// 
	// 	ERROR_IF_H_NOT(
	// 		GRAPHICS::Device::Get()->CreateDepthStencilView(
	// 			_depthStencilTexture,
	// 			&desc,
	// 			&GRAPHICS::Registry::Find<GRAPHICS::Texture>("MainDepthStencilTarget")->Get().Get()
	// 		)
	// 	);
	// }
	// 
	// // Viewport 변경
	// _viewport.TopLeftX = 0.f;
	// _viewport.TopLeftY = 0.f;
	// _viewport.Width = static_cast<float>(x);
	// _viewport.Height = static_cast<float>(y);
	// _viewport.MinDepth = 0.f;
	// _viewport.MaxDepth = 1.f;
	// 
	// 
	// SceneCamera::SetProjection(
	// 	90.f,
	// 	0.001f,
	// 	1000.f,
	// 	static_cast<float>(x),
	// 	static_cast<float>(y)
	// );
}
ENGINE_END