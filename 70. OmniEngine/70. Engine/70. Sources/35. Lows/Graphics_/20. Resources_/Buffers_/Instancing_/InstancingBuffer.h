#pragma once


#include <70. OmniEngine/70. Engine/70. Sources/44. Mathematics/Matrix.h>
#include <70. OmniEngine/70. Engine/70. Sources/30. Systems/Rendering_/RenderingSystem.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include <99. InCompleteds/HashHelper.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>

ENGINE_BEGIN
struct Instance {};

struct TransformInstance : public Instance
{
	Matrix _toW;
	Matrix _toWVP;
};

template<typename T>
concept FromInstance = VERITAS::IsParent<T, Instance>;

class C_InstancingBuffer : public BaseResource
{
private:
	using SuperType = BaseResource;


public:
	bool Verify() const override
	{
		return SuperType::Verify() && _buffer;
	}


private:
	friend class ResourceManager;

	template<typename T_Instance> requires FromInstance<T_Instance>
	void Create(const DATA_STRUCTURES::ArrayList<T_Instance>& datas)
	{
		D3D11_BUFFER_DESC bufDesc{};
		bufDesc.ByteWidth = sizeof(T_Instance) * datas.size();
		bufDesc.Usage = D3D11_USAGE_DYNAMIC;
		bufDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bufDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

		D3D11_SUBRESOURCE_DATA subResData{};
		subResData.pSysMem = datas.data();

		ERROR_IF_H_NOT(GRAPHICS::Device::Get()->CreateBuffer(&bufDesc, &subResData, _buffer.GetAddressOf()));

		_stride = sizeof(T_Instance);

		_count = datas.size();
	}


private:
	friend class Renderer;

	template<typename T_Instance> requires FromInstance<T_Instance>
	void Update(const DATA_STRUCTURES::ArrayList<T_Instance>& datas)
	{
		if (_buffer)
		{
			if (datas.size() > _count)
				Create(datas);

			D3D11_MAPPED_SUBRESOURCE mapSubRes{};
			ERROR_IF_H_NOT(GRAPHICS::Context::Get()->Map(_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubRes));
			memcpy(mapSubRes.pData, datas.data(), _stride * _count);
			GRAPHICS::Context::Get()->Unmap(_buffer.Get(), 0);

			GRAPHICS::Context::Get()->IASetVertexBuffers(HashHelper::GetEnum(HashType::InstanceSlot, ToCodeFrom<T_Instance>()), 1, _buffer.GetAddressOf(), &_stride, &_offset);
		}
	}


private:
	HardWarePtr<ID3D11Buffer> _buffer = nullptr;

	uint32 _stride = 0;

	uint32 _offset = 0;
	
	uint32 _count = 0;

};
ENGINE_END