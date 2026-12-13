/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <algorithm>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/90. Environment/_.h>


CONTAINERS_BEGIN
/* FUNCTIONS */
/* Remove */
template<typename TContainer, typename TCondition>
constexpr auto RemoveAll(TContainer& v0, TCondition&& v1) { std::erase_if(v0, Forward<TCondition>(v1)); }

/* Verify */
template<typename TContainer, typename TCondition>
constexpr bool VerifyAll(const TContainer& v0, TCondition&& v1) { return std::all_of(v0.begin(), v0.end(), Forward<TCondition>(v1)); }
template<typename TContainer, typename TCondition>
constexpr bool VerifyAny(const TContainer& v0, TCondition&& v1) { return std::any_of(v0.begin(), v0.end(), Forward<TCondition>(v1)); }
CONTAINERS_END