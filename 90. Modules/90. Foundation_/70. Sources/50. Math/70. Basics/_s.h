/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <DirectXMath.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/80. Environment/_.h>


MATH_BEGIN
/* VARIABLES */
constexpr inline float PI = DirectX::XM_PI;
constexpr inline float PI2 = DirectX::XM_2PI;


/* FUNCTIONS */
constexpr float ToRadian(float degree) { return DirectX::XMConvertToRadians(degree); }
constexpr float ToDegree(float radian) { return DirectX::XMConvertToDegrees(radian); }
MATH_END