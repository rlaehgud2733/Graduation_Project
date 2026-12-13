#pragma once

#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <70. OmniEngine/70. Engine/70. Sources/30. Systems/Rendering_/RenderingSystem.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include <70. OmniEngine/70. Engine/70. Sources/99. InCompleteds/HashHelper.h>
#include <35. Lows/Graphics_/20. Resources_/Datas_/Datas.h>


ENGINE_BEGIN
template<typename T>
concept FromIndex = VERITAS::IsParent<T, Index>;

class C_IndexBuffer : public BaseResource
{
private:
	using Superype = BaseResource;

	friend class ResourceManager;

	friend class Mesh;

public:
	bool Verify() const override { return Superype::Verify() && _buffer; }

	uint32 GetCount() const { return _count; }

private:
	template<typename T_Index> requires FromIndex<T_Index>
	void Create(const DATA_STRUCTURES::ArrayList<T_Index>& indices)
	{
		D3D11_BUFFER_DESC bufferDesc{};
		bufferDesc.ByteWidth = sizeof(T_Index) * indices.size();
		bufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
		bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

		D3D11_SUBRESOURCE_DATA subResData{};
		subResData.pSysMem = indices.data();

		ERROR_IF_H_NOT(GRAPHICS::Device::Get()->CreateBuffer(&bufferDesc, &subResData, _buffer.GetAddressOf()));

		_format = static_cast<DXGI_FORMAT>(HashHelper::GetEnum(HashType::IndexFormat, REFLECTION::Name<T_Index>()));

		_count = indices.size();
	}

	void Update()
	{
		if (_buffer)
		{
			GRAPHICS::Context::Get()->IASetIndexBuffer(_buffer.Get(), _format, _offset);
		}
	}

private:
	HardWarePtr<ID3D11Buffer> _buffer = nullptr;

	DXGI_FORMAT _format = DXGI_FORMAT_UNKNOWN;

	uint32 _offset = 0;

	uint32 _count = 0;

};
ENGINE_END