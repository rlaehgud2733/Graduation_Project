#pragma once
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <70. OmniEngine/70. Engine/70. Sources/30. Systems/Rendering_/RenderingSystem.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include <70. OmniEngine/70. Engine/70. Sources/44. Mathematics/Matrix.h>
#include <99. InCompleteds\HashHelper.h>
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN
enum class ShaderScopeType
{
	Vertex = 1 << 0,
	Pixel = 1 << 1,
	Both = Vertex | Pixel,
};

struct Constant {};

struct WorldConstant : public Constant
{
private:
	using SuperType = Constant;

public:
	ENGINE::Matrix ToWorld = ENGINE::Matrix::Identity;

};

struct SceneCameraConstant : Constant
{
private:
	using Superype = Constant;

public:
	void SetToView(const ENGINE::Matrix& toView)
	{
		ToView = toView;
		RenewalToViewProjection();
	}

	void SetToProjection(const ENGINE::Matrix& toProjection)
	{
		ToProjection = toProjection;
		RenewalToViewProjection();
	}

private:
	void RenewalToViewProjection()
	{
		ToViewProjection = ToView * ToProjection;
	}

public:
	ENGINE::Matrix ToView = ENGINE::Matrix::Identity;

	ENGINE::Matrix ToProjection = ENGINE::Matrix::Identity;

	ENGINE::Matrix ToViewProjection = ENGINE::Matrix::Identity;

};

struct Animation2DConstant : public Constant
{
private:
	using SuperType = Constant;

public:
	MATH::Vector2 _spriteOffset;

	MATH::Vector2 _spriteSize;

	MATH::Vector2 _textureSize;

	MATH::Vector2 _dummy;

};

struct CameraConstant : public Constant
{
	ENGINE::Matrix _toV = ENGINE::Matrix::Identity;
	ENGINE::Matrix _toP = ENGINE::Matrix::Identity;
	ENGINE::Matrix _toVP = ENGINE::Matrix::Identity;
};

template<typename T>
concept FromConstant = VERITAS::IsParent<T, Constant>;

class ConstantBuffer : public BaseResource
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

	template<typename T_Constant> requires FromConstant<T_Constant>
	void Create()
	{
		D3D11_BUFFER_DESC bufferDesc{};
		bufferDesc.ByteWidth = sizeof(T_Constant);
		bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
		bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

		ERROR_IF_H_NOT(GRAPHICS::Device::Get()->CreateBuffer(&bufferDesc, nullptr, _buffer.GetAddressOf()));

		_slot = HashHelper::GetEnum(HashType::ConstantSlot, REFLECTION::Name<T_Constant>());
	}


public:
	friend class Renderer;

	friend class SceneCamera;

	template<typename T_Constant> requires FromConstant<T_Constant>
	void Update(const T_Constant& data, ShaderScopeType type)
	{
		if (_buffer)
		{
			D3D11_MAPPED_SUBRESOURCE mapSubRes{};

			ERROR_IF_H_NOT(GRAPHICS::Context::Get()->Map(_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapSubRes));
			memcpy(mapSubRes.pData, &data, sizeof(T_Constant));
			GRAPHICS::Context::Get()->Unmap(_buffer.Get(), 0);
		
			if (static_cast<uint16>(type) & static_cast<uint16>(ShaderScopeType::Vertex))
			{
				GRAPHICS::Context::Get()->VSSetConstantBuffers(_slot, 1, _buffer.GetAddressOf());
			}
		
			if (static_cast<uint16>(type) & static_cast<uint16>(ShaderScopeType::Pixel))
			{
				GRAPHICS::Context::Get()->PSSetConstantBuffers(_slot, 1, _buffer.GetAddressOf());
			}
		}
	}


private:
	HardWarePtr<ID3D11Buffer> _buffer = nullptr;

	uint32 _slot = 0;

};
ENGINE_END