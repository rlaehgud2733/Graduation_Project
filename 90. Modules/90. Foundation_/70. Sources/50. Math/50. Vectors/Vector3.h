/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <windows.h>

/* Math */
#include <90. Modules/90. Foundation_/70. Sources/50. Math/90. Externals/SimpleMath_/SimpleMath.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/80. Environment/_.h>


MATH_BEGIN
/* TYPEDEFS */
using Vector3 = DirectX::SimpleMath::Vector3;


/* FUNCTIONS */
constexpr Vector3 ToRadian(const Vector3& degree) { return { ToRadian(degree.x), ToRadian(degree.y), ToRadian(degree.z) }; }
constexpr Vector3 ToDegree(const Vector3& radian) { return { ToDegree(radian.x), ToDegree(radian.y), ToDegree(radian.z) }; }
MATH_END