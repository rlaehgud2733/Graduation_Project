#pragma once
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

ENGINE_BEGIN

class Geometry;

class GeometryHelper
{
public:
	static SMART_PTRS::UniquePtr<Geometry> CreateQuad();

	static SMART_PTRS::UniquePtr<Geometry> CreateCube();

	static SMART_PTRS::UniquePtr<Geometry> CreateSphere();

	static SMART_PTRS::UniquePtr<Geometry> CreateGrid(uint32 sizeX, uint32 sizeZ);

};
ENGINE_END