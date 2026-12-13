/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <windows.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/90. Externals/SimpleMath_/SimpleMath.h>
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>
#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/10. All/_.h>


ENGINE_BEGIN
using Quaternion = DirectX::SimpleMath::Quaternion;

static Quaternion ToQuaternion(const MATH::Vector3& angle)
{
	MATH::Vector3 radian = MATH::ToRadian(angle);

	float cy = cos(radian.y * 0.5f);
	float sy = sin(radian.y * 0.5f);
	float cp = cos(radian.x * 0.5f);
	float sp = sin(radian.x * 0.5f);
	float cr = cos(radian.z * 0.5f);
	float sr = sin(radian.z * 0.5f);

	Quaternion quaternion;
	quaternion.w = cr * cp * cy + sr * sp * sy;
	quaternion.x = cr * sp * cy + sr * cp * sy;
	quaternion.y = cr * cp * sy - sr * sp * cy;
	quaternion.z = sr * cp * cy - cr * sp * sy;

	return quaternion;
}
ENGINE_END