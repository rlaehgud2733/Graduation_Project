/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <unordered_map>

/* Foundatio */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Comparation/_.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Hash/_.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/90. Environment/_.h>


DATA_STRUCTURES_BEGIN
/* TYPEDEFS */
template<typename TKey, typename TValue, typename THasher = HASH::Hasher<TKey>, typename TComparer = COMPARATION::Comparer<TKey>>
using HashMap = std::unordered_map<TKey, TValue, THasher, TComparer>;


/* FUNCTIONS */
template<typename TEmplace, typename... TEmplaceArgs, typename TKey, typename TValue, typename THasher, typename TComparer>
TValue& Emplace(HashMap<TKey, TValue, THasher, TComparer>& m, const TKey& k, TEmplaceArgs&&... a)
{
    auto it = m.find(k);

    if (it == m.end())
        return m.emplace(k, TEmplace{ Forward<TEmplaceArgs>(a)... }).first->second;

    return it->second;
}
template<typename TReturn = NullPtr, typename TKey, typename TValue, typename THasher, typename TComparer>
auto Lookup(const HashMap<TKey, TValue, THasher, TComparer>& m, const TKey& k)
{
    using TResult = Conditional<IsSame<TReturn, NullPtr>, TValue, TReturn>;

    auto it = m.find(k);

    if (it == m.end())
        return TResult{ nullptr };

    return TResult{ it->second };
}
DATA_STRUCTURES_END