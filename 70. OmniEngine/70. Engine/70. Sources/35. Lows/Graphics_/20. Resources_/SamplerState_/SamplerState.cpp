#include "SamplerState.h"
#include <30. Systems/Rendering_/RenderingSystem.h>

ENGINE_BEGIN
SamplerState::SamplerState()
{
	D3D11_SAMPLER_DESC desc{};
	desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	desc.BorderColor[0] = 1.f;
	desc.BorderColor[1] = 0.f;
	desc.BorderColor[2] = 0.f;
	desc.BorderColor[3] = 1.f;
	desc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	desc.MaxAnisotropy = 16;
	desc.MaxLOD = FLT_MIN;
	desc.MaxLOD = FLT_MAX;
	desc.MipLODBias = 0.f;

	GRAPHICS::Device::Get()->CreateSamplerState(&desc, _source.GetAddressOf());
}

void SamplerState::Bind()
{
	GRAPHICS::Context::Get()->PSSetSamplers(0, 1, _source.GetAddressOf());
}
ENGINE_END