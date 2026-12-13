/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Primitives */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* DataStructure */
#include <array>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/90. Environment/_.h>


DATA_STRUCTURES_BEGIN
/* TYPEDEFS */
template<typename TElement, Size Size>
using Array = std::array<TElement, Size>;
DATA_STRUCTURES_END