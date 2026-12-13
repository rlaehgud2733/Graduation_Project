/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <windows.h>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* Math */
#include <90. Modules/90. Foundation_/70. Sources/50. Math/90. Externals/SimpleMath_/SimpleMath.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/80. Environment/_.h>


MATH_BEGIN
/* TYPEDEFS */
using Vector2 = DirectX::SimpleMath::Vector2;


/* FUNCTIONS */
constexpr Vector2 Abs(const Vector2& v) { return { VERITAS::Abs(v.x), VERITAS::Abs(v.y) }; }
MATH_END