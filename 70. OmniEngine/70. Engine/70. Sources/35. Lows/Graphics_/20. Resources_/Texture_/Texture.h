#pragma once

#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/20. Advenceds_/Variables.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/20. Advenceds_/Functions.h>

ENGINE_BEGIN
class Texture : public BaseResource
{
private:
	using SuperType = BaseResource;


public:
	bool Verify() const override
	{
		return SuperType::Verify() && _rawTexture;
	}

	auto& GetSize() const
	{
		return _size;
	}

	ID3D11ShaderResourceView* GetSRV() const { return _rawTexture.Get(); }

private:
	friend class ResourceManager;

	void Create(STRINGS::UTFString texName)
	{
		DirectX::TexMetadata texMetaData;
		DirectX::ScratchImage scrachImg;
		ERROR_IF_H_NOT(DirectX::LoadFromWICFile(STRINGS::ToWide(TexturesPath + texName).data(), DirectX::WIC_FLAGS_NONE, &texMetaData, scrachImg));
		ERROR_IF_H_NOT(DirectX::CreateShaderResourceView(GRAPHICS::Device::Get(), scrachImg.GetImages(), scrachImg.GetImageCount(), texMetaData, _rawTexture.GetAddressOf()));

		_size.x = texMetaData.width;
		_size.y = texMetaData.height;
	}


private:
	friend class Material;

	void Update()
	{
		if (_rawTexture)
		{
			GRAPHICS::Context::Get()->PSSetShaderResources(0, 1, _rawTexture.GetAddressOf());
		}
	}


private:
	HardWarePtr<ID3D11ShaderResourceView> _rawTexture;

	MATH::Vector2 _size;

};
ENGINE_END