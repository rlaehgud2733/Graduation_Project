/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <functional>
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
#define COMPARATION VERITAS::Comparation
#define COMPARATION_BEGIN namespace COMPARATION {
#define COMPARATION_END }
#define COMPARATION_USING using namespace COMPARATION


COMPARATION_BEGIN
/* TYPES */
template<typename T>
struct Comparer
{
    bool operator()(const T& l, const T& r) const { return std::equal_to<T>{}(l, r); }
};
COMPARATION_END