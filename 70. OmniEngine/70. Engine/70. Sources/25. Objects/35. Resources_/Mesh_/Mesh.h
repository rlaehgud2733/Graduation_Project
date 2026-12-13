#pragma once

#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include "70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/EngineResource.h"
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Buffers_/Vertex_/VertexBuffer.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Buffers_/Index_/IndexBuffer.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/80. Basics/_s.h>

ENGINE_BEGIN
class Mesh : public EngineResource
{
private:
	REFLECT_TYPE(Mesh, EngineResource)

	using SuperType = EngineResource;


public:
	bool Verify() const override
	{
		return SuperType::Verify() && CONTAINERS::VerifyAll(_vertexBuffers, [](auto& vertexBuf) { return vertexBuf->Verify(); }) && _indexBuffer->Verify();
	}


public:
	friend class Renderer;

	void Update()
	{
		for (auto& vertexBuffer : _vertexBuffers)
		{
			vertexBuffer->Update();
		}

		if (_indexBuffer)
		{
			_indexBuffer->Update();
		}
	}


public:
	const auto& GetVertexBuffers() const { return _vertexBuffers; }
	
	void SetVertexBuffers(const DATA_STRUCTURES::ArrayList<SMART_PTRS::WeakPtr<C_VertexBuffer>>& vertexBufs) { _vertexBuffers = vertexBufs; }

	void SetVertexBuffers(DATA_STRUCTURES::ArrayList<SMART_PTRS::WeakPtr<C_VertexBuffer>>&& vertexBufs) { _vertexBuffers = Move(vertexBufs); }

private:
	DATA_STRUCTURES::ArrayList<SMART_PTRS::WeakPtr<C_VertexBuffer>> _vertexBuffers;


public:
	const auto& GetIndexBuffer() const { return _indexBuffer; }

	void SetIndexBuffer(const SMART_PTRS::WeakPtr<C_IndexBuffer>& indexBuf) { _indexBuffer = indexBuf; }

	void SetIndexBuffer(SMART_PTRS::WeakPtr<C_IndexBuffer>&& indexBuf) { _indexBuffer = Move(indexBuf); }

private:
	SMART_PTRS::WeakPtr<C_IndexBuffer> _indexBuffer;

	int32 _id;
	REFLECT_FIELD(_id)

};
ENGINE_END