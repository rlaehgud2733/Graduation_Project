/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <windows.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/90. Externals/SimpleMath_/SimpleMath.h>
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>
#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <70. OmniEngine/70. Engine/70. Sources/44. Mathematics/Quaternion.h>


ENGINE_BEGIN
using Matrix = DirectX::SimpleMath::Matrix;


static Matrix CreatePosition(const MATH::Vector3& position)
{
	return ENGINE::Matrix::CreateTranslation(position);
}

static Matrix CreateRotation(const Quaternion& rotation)
{
	// Rotate to z-x-y
	return ENGINE::Matrix::CreateFromQuaternion(rotation);
}

static Matrix CreateScale(const MATH::Vector3& scale)
{
	return ENGINE::Matrix::CreateScale(scale);
}

static Matrix CreateTransfomation(const MATH::Vector3& scale, const Quaternion& rotation, const MATH::Vector3& position)
{
	return CreateScale(scale) * CreateRotation(rotation) * CreatePosition(position);
}
ENGINE_END