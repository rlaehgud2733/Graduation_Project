/* PRAGAMS */
#pragma once

#include <90. Modules/90. Foundation_/70. Sources/50. Math/10. All/_.h>
#include <70. OmniEngine/70. Engine/70. Sources/44. Mathematics/Quaternion.h>
#include <70. OmniEngine/70. Engine/70. Sources/44. Mathematics/Matrix.h>

struct TransformData
{
    MATH::Vector3 Pos = MATH::Vector3::Zero;
    ENGINE::Quaternion Rot = ENGINE::Quaternion::Identity;
    MATH::Vector3 Sca = MATH::Vector3::One;
    ENGINE::Matrix ToOut = ENGINE::Matrix::Identity;
};