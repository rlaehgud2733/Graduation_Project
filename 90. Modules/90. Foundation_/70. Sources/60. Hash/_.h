/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <typeinfo>
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
#define HASH VERITAS::Hash
#define HASH_BEGIN namespace HASH {
#define HASH_END }
#define HASH_USING using namespace HASH


HASH_BEGIN
/* TYPEDEFS */
using Code = size_t;


/* FUNCTIONS */
template<typename T>
inline Code ToCodeFrom() { return typeid(T).hash_code(); }


/* TYPES */
template<typename T>
struct Hasher
{
    Code operator()(const T& v) const { return std::hash<T>{}(v); }
};
HASH_END