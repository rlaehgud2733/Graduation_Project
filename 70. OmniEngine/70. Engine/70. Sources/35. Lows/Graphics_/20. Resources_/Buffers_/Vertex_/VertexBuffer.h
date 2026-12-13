#pragma once

#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include <70. OmniEngine\70. Engine\70. Sources\30. Systems\Rendering_/RenderingSystem.h>
#include <99. InCompleteds/HashHelper.h>
#include <35. Lows/Graphics_/20. Resources_/Datas_/Datas.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>

ENGINE_BEGIN
template<typename T>
concept FromVertex = VERITAS::IsParent<T, Vertex>;

class C_VertexBuffer : public BaseResource
{
private:
	using SuperType = BaseResource;


public:
	bool Verify() const override { return SuperType::Verify() && _buffer; }


private:
	friend class ResourceManager;

	template<typename T_Vertex> requires FromVertex<T_Vertex>
	void Create(const DATA_STRUCTURES::ArrayList<T_Vertex>& vertices)
	{
		D3D11_BUFFER_DESC bufferDesc{};
		bufferDesc.ByteWidth = sizeof(T_Vertex) * vertices.size();
		bufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
		bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

		D3D11_SUBRESOURCE_DATA subResData{};
		subResData.pSysMem = vertices.data();

		ERROR_IF_H_NOT(GRAPHICS::Device::Get()->CreateBuffer(&bufferDesc, &subResData, _buffer.GetAddressOf()));

		_slot = HashHelper::GetEnum(HashType::VertexSlot, REFLECTION::Name<T_Vertex>());

		_stride = sizeof(T_Vertex);
	}


private:
	friend class Mesh;

	void Update()
	{
		if (_buffer)
		{
			GRAPHICS::Context::Get()->IASetVertexBuffers(_slot, 1, _buffer.GetAddressOf(), &_stride, &_offset);
		}
	}


private:
	HardWarePtr<ID3D11Buffer> _buffer = nullptr;

	uint32 _slot = 0;

	uint32 _stride = 0;

	uint32 _offset = 0;

};
ENGINE_END