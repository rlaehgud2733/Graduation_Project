#pragma once

#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Shaders_/Shader.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/InputLayout_/InputLayout.h>
#include <30. Systems/Rendering_/RenderingSystem.h>

ENGINE_BEGIN
class C_VertexShader : public C_Shader
{
private:
	using SuperType = C_Shader;


public:
	bool Verify() const override
	{
		return SuperType::Verify() && _rawVertexShader && _inputLayout->Verify();
	}


private:
	friend class ResourceManager;

	void Create(
		const STRINGS::UTFString& hlslName,
		const STRINGS::UTFString& vsName,
		const STRINGS::UTFString& vsVer) override
	{
		SuperType::Create(hlslName, vsName, vsVer);

		ERROR_IF_H_NOT(GRAPHICS::Device::Get()->CreateVertexShader(
			GetBlob()->GetBufferPointer(),
			GetBlob()->GetBufferSize(),
			nullptr,
			_rawVertexShader.GetAddressOf()));

		_inputLayout->Create(GetBlob());
	}


private:
	friend class C_ShaderBundle;

	void Update()
	{
		if (_rawVertexShader && _inputLayout)
		{
			GRAPHICS::Context::Get()->VSSetShader(_rawVertexShader.Get(), nullptr, 0);

			_inputLayout->Update();
		}
	}


private:
	HardWarePtr<ID3D11VertexShader> _rawVertexShader;

	SMART_PTRS::UniquePtr<InputLayout> _inputLayout{ Val<OverloadTag> };

};
ENGINE_END