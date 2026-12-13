#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Verification/_.h>

ENGINE_BEGIN
enum class BaseResourceType
{
	VertexBuffer,
	IndexBuffer,
	ConstantBuffer,
	InstancingBuffer,
	Texture,
	VertexShader,
	PixelShader,

	Count,
};

class BaseResource : public VERIFICATION::IVerify
{
public:
	BaseResource() = default;

	virtual ~BaseResource() = default;

	BaseResource(const BaseResource&) = delete;

public:
	bool Verify() const override { return true; }

};
ENGINE_END