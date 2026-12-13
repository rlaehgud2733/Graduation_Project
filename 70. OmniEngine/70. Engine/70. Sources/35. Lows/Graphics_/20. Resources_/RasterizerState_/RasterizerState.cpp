#include "RasterizerState.h"
#include <30. Systems/Rendering_/RenderingSystem.h>

ENGINE_BEGIN
RasterizerState::RasterizerState()
{
	D3D11_RASTERIZER_DESC desc{};
	desc.FillMode = D3D11_FILL_SOLID;
	desc.CullMode = D3D11_CULL_NONE;
	desc.FrontCounterClockwise = false;
	desc.DepthBiasClamp = 1.f;
	GRAPHICS::Device::Get()->CreateRasterizerState(&desc, _source.GetAddressOf());
}

void RasterizerState::Bind()
{
	GRAPHICS::Context::Get()->RSSetState(_source.Get());
}
ENGINE_END