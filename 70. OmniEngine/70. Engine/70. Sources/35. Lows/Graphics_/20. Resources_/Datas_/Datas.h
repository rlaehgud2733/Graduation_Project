#pragma once


#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/10. All/_.h>

ENGINE_BEGIN
struct Vertex {};

struct BasicVertex : public Vertex
{
private:
	using SuperType = Vertex;

public:
	BasicVertex(const MATH::Vector3& pos, const MATH::Vector3& normal, const MATH::Vector3& tangent, const MATH::Vector2& uv) : Pos(pos), Normal(normal), Tangent(tangent), UV(uv) {}

public:
	MATH::Vector3 Pos;
	MATH::Vector3 Normal;
	MATH::Vector3 Tangent;
	MATH::Vector2 UV;

};

struct ColorVertex : public Vertex
{
private:
	using SuperType = Vertex;

public:
	ColorVertex(const ENGINE::Color& color) : Color(color) {}

public:
	ENGINE::Color Color;

};

struct AnimationVertex : public Vertex
{
private:
	using SuperType = Vertex;

public:
	AnimationVertex(const MATH::Vector4& blendWeight, const MATH::Vector4& blendIndices) : BlendWeight(blendWeight), BlendIndices(blendIndices) {}

public:
	MATH::Vector4 BlendWeight;
	MATH::Vector4 BlendIndices;

};

struct Index {};

struct Int8Index : public Index
{
private:
	using SuperType = Index;

public:
	Int8Index(uint8 order) : Order(order) {}

public:
	uint8 Order;

};

struct Int16Index : public Index
{
private:
	using SuperType = Index;

public:
	Int16Index(uint16 order) : Order(order) {}

public:
	uint16 Order;

};

struct Int32Index : public Index
{
private:
	using SuperType = Index;

public:
	Int32Index(int32 order) : Order(order) {}

public:
	int32 Order;

};
ENGINE_END