#pragma once

enum class ShaderType
{
	Vertex,
	Pixel,

	Count,
};

enum class VertexSlotType
{
	Basic,
	Color,
	Animation,

	Count,
};

enum class InstanceSlotType
{
	Transfom = VertexSlotType::Count,

	Count,
};

enum class ConstantSlotType
{
	World,
	SceneCamera,
	Animation2D,

	Count,
};

enum class IndexFormatType
{
	int8 = DXGI_FORMAT::DXGI_FORMAT_R8_UINT,
	int16 = DXGI_FORMAT::DXGI_FORMAT_R16_UINT,
	int32 = DXGI_FORMAT::DXGI_FORMAT_R32_UINT,

	Count = 3,
};