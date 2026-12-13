#include "GeometryHelper.h"
#include "Geometry.h"
#include <35. Lows/Graphics_/20. Resources_/Datas_/Datas.h>
#include <45. Basics/20. Advenceds_/Variables.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

ENGINE_BEGIN
SMART_PTRS::UniquePtr<Geometry> GeometryHelper::CreateQuad()
{
	// { 1.f, 1.f }
	// { 1.f, 0.f }
	// { 0.f, 1.f }
	// { 0.f, 0.f }

	SMART_PTRS::UniquePtr<Geometry> geometry = new Geometry;
	geometry->_basicVertices =
	{
		{ { -0.5f, -0.5f, 0.f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 0.f, 1.f } },
		{ { -0.5f,  0.5f, 0.f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 0.f, 0.f } },
		{ {  0.5f, -0.5f, 0.f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 1.f, 1.f } },
		{ {  0.5f,  0.5f, 0.f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 1.f, 0.f } },
	};
	geometry->_int8Indices =
	{
		0, 1, 2,
		2, 1, 3,
	};
	return geometry;
}

SMART_PTRS::UniquePtr<Geometry> GeometryHelper::CreateCube()
{
	SMART_PTRS::UniquePtr<Geometry> geometry = new Geometry;
	auto& baseVertices = geometry->_basicVertices;
	auto& int8Indices = geometry->_int8Indices;
	baseVertices.reserve(24);
	int8Indices.reserve(36);

	// backward
	baseVertices.push_back({ { -0.5f, -0.5f, -0.5f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 0.f, 1.f } });
	baseVertices.push_back({ { -0.5f,  0.5f, -0.5f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 0.f, 0.f } });
	baseVertices.push_back({ {  0.5f,  0.5f, -0.5f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 1.f, 0.f } });
	baseVertices.push_back({ {  0.5f, -0.5f, -0.5f }, { 0.f, 0.f, -1.f }, { 0.f, 0.f, 0.f }, { 1.f, 1.f } });
	int8Indices.push_back(0); int8Indices.push_back(1); int8Indices.push_back(2);
	int8Indices.push_back(0); int8Indices.push_back(2); int8Indices.push_back(3);

	// right
	baseVertices.push_back({ { 0.5f, -0.5f, -0.5f }, { 1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 1.f } });
	baseVertices.push_back({ { 0.5f,  0.5f, -0.5f }, { 1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 0.f } });
	baseVertices.push_back({ { 0.5f,  0.5f,  0.5f }, { 1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 0.f } });
	baseVertices.push_back({ { 0.5f, -0.5f,  0.5f }, { 1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 1.f } });
	int8Indices.push_back(4); int8Indices.push_back(5); int8Indices.push_back(6);
	int8Indices.push_back(4); int8Indices.push_back(6); int8Indices.push_back(7);

	// forward
	baseVertices.push_back({ {  0.5f, -0.5f,  0.5f }, { 0.f, 0.f, 1.f }, { 0.f, 0.f, 0.f }, { 0.f, 1.f } });
	baseVertices.push_back({ {  0.5f,  0.5f,  0.5f }, { 0.f, 0.f, 1.f }, { 0.f, 0.f, 0.f }, { 0.f, 0.f } });
	baseVertices.push_back({ { -0.5f,  0.5f,  0.5f }, { 0.f, 0.f, 1.f }, { 0.f, 0.f, 0.f }, { 1.f, 0.f } });
	baseVertices.push_back({ { -0.5f, -0.5f,  0.5f }, { 0.f, 0.f, 1.f }, { 0.f, 0.f, 0.f }, { 1.f, 1.f } });
	int8Indices.push_back(8); int8Indices.push_back(9);  int8Indices.push_back(10);
	int8Indices.push_back(8); int8Indices.push_back(10); int8Indices.push_back(11);

	// left
	baseVertices.push_back({ { -0.5f, -0.5f,  0.5f }, { -1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 1.f } });
	baseVertices.push_back({ { -0.5f,  0.5f,  0.5f }, { -1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 0.f } });
	baseVertices.push_back({ { -0.5f,  0.5f, -0.5f }, { -1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 0.f } });
	baseVertices.push_back({ { -0.5f, -0.5f, -0.5f }, { -1.f, 0.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 1.f } });
	int8Indices.push_back(12); int8Indices.push_back(13); int8Indices.push_back(14);
	int8Indices.push_back(12); int8Indices.push_back(14); int8Indices.push_back(15);

	// up
	baseVertices.push_back({ { -0.5f,  0.5f, -0.5f }, { 0.f, 1.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 1.f } });
	baseVertices.push_back({ { -0.5f,  0.5f,  0.5f }, { 0.f, 1.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 0.f } });
	baseVertices.push_back({ {  0.5f,  0.5f,  0.5f }, { 0.f, 1.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 0.f } });
	baseVertices.push_back({ {  0.5f,  0.5f, -0.5f }, { 0.f, 1.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 1.f } });
	int8Indices.push_back(16); int8Indices.push_back(17); int8Indices.push_back(18);
	int8Indices.push_back(16); int8Indices.push_back(18); int8Indices.push_back(19);

	// down
	baseVertices.push_back({ { -0.5f, -0.5f,  0.5f }, { 0.f, -1.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 1.f } });
	baseVertices.push_back({ { -0.5f, -0.5f, -0.5f }, { 0.f, -1.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.f, 0.f } });
	baseVertices.push_back({ {  0.5f, -0.5f, -0.5f }, { 0.f, -1.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 0.f } });
	baseVertices.push_back({ {  0.5f, -0.5f,  0.5f }, { 0.f, -1.f, 0.f }, { 0.f, 0.f, 0.f }, { 1.f, 1.f } });
	int8Indices.push_back(20); int8Indices.push_back(21); int8Indices.push_back(22);
	int8Indices.push_back(20); int8Indices.push_back(22); int8Indices.push_back(23);

	return geometry;
}

SMART_PTRS::UniquePtr<Geometry> GeometryHelper::CreateSphere()
{
	float radius = 0.5f;
	uint32 vCount = 20;
	uint32 hCount = 20;
	float vAngle = MATH::PI / vCount;
	float hAngle = MATH::PI2 / hCount;
	float deltaV = 1.f / vCount;
	float deltaU = 1.f / hCount;

	SMART_PTRS::UniquePtr<Geometry> geometry = new Geometry;
	auto& baseVertices = geometry->_basicVertices;
	auto& int16Indices = geometry->_int16Indices;
	baseVertices.reserve(2 + (vCount - 1) * (hCount + 1));
	int16Indices.reserve(3 * (2 * hCount * (vCount - 1)));

	// Top Vertex
	baseVertices.push_back({ { 0.f, radius, 0.f }, { 0.f, radius, 0.f }, { 0.f, 0.f, 0.f }, { 0.5f, 0.0f } });

	// Middle Vertices
	float yRad, yCos, ySin, xRad, xCos, xSin;
	MATH::Vector3 position;
	for (uint32 y = 1; y < vCount; ++y)
	{
		yRad = y * vAngle;
		yCos = cosf(yRad); ySin = sinf(yRad);
		for (uint32 x = 0; x <= hCount; ++x)
		{
			xRad = x * hAngle;
			xCos = cosf(xRad); xSin = sinf(xRad);
			position = { radius * ySin * xCos, radius * yCos, radius * ySin * xSin };
			baseVertices.push_back({ position, position.Normalized(), {0.f, 0.f, 0.f}, {deltaU * x, deltaV * y}});
		}
	}

	// Bottom Vertex
	baseVertices.push_back({ { 0.f, -radius, 0.f }, { 0.f, -1.f, 0.f }, { 0.f, 0.f, 0.f }, { 0.5f, 1.0f } });

	// Top Index
	for (uint32 i = 0; i < hCount; ++i)
	{
	 	//  [0]
	 	//   |  \
	 	//  [i+1]-[i+2]
		int16Indices.push_back(0);
	 	int16Indices.push_back(i + 2);
	 	int16Indices.push_back(i + 1);
	}
	
	// Middle Indices
	uint32 offset = hCount + 1;
	for (uint32 y = 0; y < vCount - 2; ++y)
	{
		for (uint32 x = 0; x < hCount; ++x)
		{
			//  [y, x]-[y, x+1]
			//  |		/
			//  [y+1, x]
			int16Indices.push_back(1 + (y) * offset + (x));
			int16Indices.push_back(1 + (y) * offset + (x + 1));
			int16Indices.push_back(1 + (y + 1) * offset + (x));

			//			   [y, x+1]
			//			  /	      |
			//  [y+1, x]-[y+1, x+1]
			int16Indices.push_back(1 + (y + 1) * offset + (x));
			int16Indices.push_back(1 + (y)*offset + (x + 1));
			int16Indices.push_back(1 + (y + 1) * offset + (x + 1));
		}
	}
	
	// Bottom Index
	uint32 bottomIndex = static_cast<uint32>((baseVertices.size() - 1));
	uint32 revOffset = bottomIndex - offset;
	for (uint32 i = 0; i < hCount; ++i)
	{
		//  [last+i]-[last+i+1]
		//  |      /
		//  [bottom]
		int16Indices.push_back(bottomIndex);
		int16Indices.push_back(revOffset + i);
		int16Indices.push_back(revOffset + i + 1);
	}

	return geometry;
}

SMART_PTRS::UniquePtr<Geometry> GeometryHelper::CreateGrid(uint32 sizeX, uint32 sizeZ)
{
	SMART_PTRS::UniquePtr<Geometry> geometry = new Geometry;
	auto& baseVertices = geometry->_basicVertices;
	auto& int16Indices = geometry->_int16Indices;
	baseVertices.reserve((sizeX + 1) * (sizeZ + 1));
	int16Indices.reserve(sizeX * sizeZ * 6);

	for (uint32 z = 0; z <= sizeZ; ++z)
	{
		for (uint32 x = 0; x <= sizeX; ++x)
		{
			baseVertices.push_back({ { static_cast<float>(x), 0.f,  static_cast<float>(z) }, { 0.f, 1.f, 0.f }, { 0.f, 0.f, 0.f }, { static_cast<float>(x), sizeZ - static_cast<float>(z) } });
		}
	}

	for (uint32 z = 0; z < sizeZ; ++z)
	{
		for (uint32 x = 0; x < sizeX; ++x)
		{
			//  [0]
			//   |	\
			//  [2] - [1]
			int16Indices.push_back((sizeX + 1) * (z + 1) + (x));
			int16Indices.push_back((sizeX + 1) * (z) + (x + 1));
			int16Indices.push_back((sizeX + 1) * (z) + (x));

			//  [1] - [2]
			//   	\  |
			//		  [0]
			int16Indices.push_back((sizeX + 1) * (z) + (x + 1));
			int16Indices.push_back((sizeX + 1) * (z + 1) + (x));
			int16Indices.push_back((sizeX + 1) * (z + 1) + (x + 1));
		}
	}

	return geometry;
}
ENGINE_END