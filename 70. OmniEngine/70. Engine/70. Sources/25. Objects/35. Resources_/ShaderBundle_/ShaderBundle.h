#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/EngineResource.h>
#include "70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Shaders_/Vertex_/VertexShader.h"
#include "70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Shaders_/Pixel_/PixelShader.h"


ENGINE_BEGIN
class C_ShaderBundle : public EngineResource
{
private:
	using SuperType = EngineResource;


public:
	bool Verify() const override
	{
		return SuperType::Verify() && _vertexShader->Verify() && _pixelShader->Verify();
	}


private:
	friend class Material;

	void Update()
	{
		if (_vertexShader)
		{
			_vertexShader->Update();
		}

		if (_pixelShader)
		{
			_pixelShader->Update();
		}
	}


public:
	const auto& GetVertexShader() const { return _vertexShader; }

	void SetVertexShader(const SMART_PTRS::WeakPtr<C_VertexShader>& vertexShader) { _vertexShader = vertexShader; }

	void SetVertexShader(SMART_PTRS::WeakPtr<C_VertexShader>&& vertexShader) { _vertexShader = Move(vertexShader); }

private:
	SMART_PTRS::WeakPtr<C_VertexShader> _vertexShader;


public:
	const auto& GetPixelShader() const { return _pixelShader; }

	void SetPixelShader(const SMART_PTRS::WeakPtr<C_PixelShader>& pixelShader) { _pixelShader = pixelShader; }

	void SetPixelShader(SMART_PTRS::WeakPtr<C_PixelShader>&& pixelShader) { _pixelShader = Move(pixelShader); }

private:
	SMART_PTRS::WeakPtr<C_PixelShader> _pixelShader;

};
ENGINE_END