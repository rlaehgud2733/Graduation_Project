/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <algorithm>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* String */
#include <string>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/90. Environment/_.h>


STRINGS_BEGIN
/* TYPEDEFS */
using UTFString = std::basic_string<utfchar>;
using WideString = std::basic_string<widechar>;


/* CONCEPTS */
template<typename T>
concept IsString = IsSameAny<T, UTFString, WideString>;
template<typename T>
concept IsStringWithoutRef = IsSameAny<RefRemoved<T>, UTFString, WideString>;


/* FUNCTIONS */
template<typename T> requires IsString<T>
constexpr T ToLower(const T& v)
{
    T result(v.size(), '\0');
    std::transform(v.begin(), v.end(), result.begin(), VERITAS::ToLower<typename T::value_type>);
    return result;
}
template<typename T> requires IsStringWithoutRef<T>
constexpr T&& ToLower(T&& v)
{
    std::transform(v.begin(), v.end(), v.begin(), VERITAS::ToLower<typename RefRemoved<T>::value_type>);
    return Forward<T>(v);
}
STRINGS_END


VERITAS_BEGIN
/* OPERATPR */
constexpr STRINGS::UTFString operator+(const UTFCharsView& l, const UTFCharsView& r)
{
    STRINGS::UTFString result;
    result.reserve(l.size() + r.size());
    result.append(l);
    result.append(r);
    return result;
}
VERITAS_END