#pragma once

#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Shaders_/Shader.h>


ENGINE_BEGIN
class C_PixelShader : public C_Shader
{
private:
	using SuperType = C_Shader;


public:
	bool Verify() const override
	{
		return SuperType::Verify() && _rawPixelShader;
	}


private:
	friend class ResourceManager;

	void Create(
		const STRINGS::UTFString& hlslName,
		const STRINGS::UTFString& psName,
		const STRINGS::UTFString& psVer) override
	{
		SuperType::Create(hlslName, psName, psVer);

		ERROR_IF_H_NOT(GRAPHICS::Device::Get()->CreatePixelShader(
			GetBlob()->GetBufferPointer(),
			GetBlob()->GetBufferSize(),
			nullptr,
			_rawPixelShader.GetAddressOf()));
	}


private:
	friend class C_ShaderBundle;

	void Update()
	{
		GRAPHICS::Context::Get()->PSSetShader(_rawPixelShader.Get(), nullptr, 0);
	}


public:
	HardWarePtr<ID3D11PixelShader> _rawPixelShader;

};
ENGINE_END