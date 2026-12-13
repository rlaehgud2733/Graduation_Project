/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Hash */
#include <90. Modules/90. Foundation_/70. Sources/60. Hash/_.h>

/* DataStructure */
#include <unordered_set>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/90. Environment/_.h>


DATA_STRUCTURES_BEGIN
/* TYPEDEFS */
template<typename TElement>
using HashSet = std::unordered_set<TElement, HASH::Hasher<TElement>>;
DATA_STRUCTURES_END