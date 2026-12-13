/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/10. All/_.h>


/* TYPEDEFS */
ENGINE_BEGIN
template<typename T>
using HardWarePtr = Microsoft::WRL::ComPtr<T>;

using Color = MATH::Vector4;
ENGINE_END