#pragma once


#include <90. Modules/90. Foundation_/70. Sources/60. Verification/_.h>
#include <35. Lows/Graphics_/20. Resources_/Datas_/Datas.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>

ENGINE_BEGIN
class Geometry : public VERIFICATION::IVerify
{
private:
	friend class GeometryHelper;

public:
	bool Verify() const override
	{
		return !_basicVertices.empty() && (!_int8Indices.empty() || !_int16Indices.empty() || !_int32Indices.empty());
	}

	const auto& GetBasicVertices() const { return _basicVertices; }

	const auto& GetColorVertices() const { return _colorVertices; }

	const auto& GetAnimVertices() const { return _animVertecies; }

	const auto& GetInt8Indices() const { return _int8Indices; }

	const auto& GetInt16Indices() const { return _int16Indices; }

	const auto& GetInt32Indices() const { return _int32Indices; }

private:
	DATA_STRUCTURES::ArrayList<BasicVertex> _basicVertices;

	DATA_STRUCTURES::ArrayList<ColorVertex> _colorVertices;

	DATA_STRUCTURES::ArrayList<AnimationVertex> _animVertecies;

	DATA_STRUCTURES::ArrayList<Int8Index> _int8Indices;

	DATA_STRUCTURES::ArrayList<Int16Index> _int16Indices;

	DATA_STRUCTURES::ArrayList<Int32Index> _int32Indices;

};
ENGINE_END