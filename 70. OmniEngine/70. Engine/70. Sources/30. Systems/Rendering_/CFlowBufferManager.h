#pragma once

#include <35. Lows/Graphics_/20. Resources_/Buffers_/Instancing_/InstancingBuffer.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Buffers_/Constants_/ConstantBuffer.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Enums.h>

#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Array.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/12. All/_.h>

ENGINE_BEGIN
class CFlowBufferManager
{
	friend class Runner;

private:
	void Init();
	void End();

public:
	template<typename T> requires IsParent<T, Instance>
	void Update(const DATA_STRUCTURES::ArrayList<T>& datas)
	{
		if (_iBuffers[static_cast<uint32>(T::_slot) - static_cast<uint32>(VertexSlotType::Count)])
		{			  
			_iBuffers[static_cast<uint32>(T::_slot) - static_cast<uint32>(VertexSlotType::Count)]->Update(datas);
		}
	}

	template<typename T> requires IsParent<T, Instance>
	void Creator()
	{
		if (!_iBuffers[static_cast<uint32>(T::_slot) - static_cast<uint32>(VertexSlotType::Count)])
		{
			_iBuffers[static_cast<uint32>(T::_slot) - static_cast<uint32>(VertexSlotType::Count)] = SMART_PTRS::UniquePtr<C_InstancingBuffer>(new C_InstancingBuffer);
		}
	}

private:
	DATA_STRUCTURES::Array<SMART_PTRS::UniquePtr<C_InstancingBuffer>, static_cast<uint32>(InstanceSlotType::Count) - static_cast<uint32>(VertexSlotType::Count)> _iBuffers;

public:
	template<typename T> requires IsParent<T, Constant>
	void Update(const T& data, ShaderType type)
	{
		// if (_cBuffers[static_cast<uint32>(TElement::_slot)])
		// {
		// 	_cBuffers[static_cast<uint32>(TElement::_slot)]->Update<TElement>(data, type);
		// }
	}

	template<typename T> requires IsParent<T, Constant>
	void Creator()
	{
		if (!_cBuffers[static_cast<uint32>(T::_slot)])
		{
			_cBuffers[static_cast<uint32>(T::_slot)] = SMART_PTRS::UniquePtr<ConstantBuffer>{ Val<OverloadTag> };
			_cBuffers[static_cast<uint32>(T::_slot)]->Creator<T>();
		}
	}

private:
	DATA_STRUCTURES::Array<SMART_PTRS::UniquePtr<ConstantBuffer>, static_cast<uint32>(ConstantSlotType::Count)> _cBuffers;

};

ENGINE_END