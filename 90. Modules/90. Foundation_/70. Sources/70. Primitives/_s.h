/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <cstddef>
#include <limits>
#include <utility>
#include <cstdint>
#include <string_view>

/* Constraint */
#include <type_traits>
#include <concepts>

/* Environment */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Access Modifier */
#define PRI private:
#define PRO protected:
#define PUB public:

/* Lifecycle */
#define BASIC_LIFECYCLE(Type)           \
Type() = default;                       \
Type(const Type&) = delete;             \
~Type() = default;                      \
Type& operator=(const Type&) = delete;

/* Character */
#define TO_CHARS_IMPL(Name) #Name
#define TO_CHARS(Name) TO_CHARS_IMPL(Name)


VERITAS_BEGIN
/* TYPEDEFS */
/* Type */
template<bool Condition, typename TTrue, typename TFalse>
using Conditional = std::conditional_t<Condition, TTrue, TFalse>;

/* CV */
template<typename T>
using CVRemoved = std::remove_cv_t<T>;

/* Ptr */
using NullPtr = std::nullptr_t;
template<typename T>
using PtrRemoved = std::remove_pointer_t<T>;
template<typename T>
using PtrCVRemoved = CVRemoved<PtrRemoved<T>>;

/* Ref */
template<typename T>
using RefRemoved = std::remove_reference_t<T>;
template<typename T>
using RefCVRemoved = CVRemoved<RefRemoved<T>>;

/* Parameter */
using OverloadTag = std::in_place_t;

/* Char */
using utfchar = char;
using widechar = wchar_t;
using UTFCharsView = std::basic_string_view<utfchar>;
using WideCharsView = std::basic_string_view<widechar>;

/* Int */
using int8 = int8_t;
using int16 = int16_t;
using int32 = int32_t;
using int64 = int64_t;
using uint8 = uint8_t;
using uint16 = uint16_t;
using uint32 = uint32_t;
using uint64 = uint64_t;
template<typename T>
using SignedInt = std::make_signed_t<T>;
template<typename T>
using UnsignedInt = std::make_unsigned_t<T>;

/* Array */
using Size = uint32;
using Index = uint32;


/* CONCEPTS */
/* Same */
template<typename T0, typename T1>
concept IsSame = std::same_as<T0, T1>;
template<typename T, typename... TArgs>
concept IsSameAny = (IsSame<T, TArgs> || ...);

/* Substitution */
template<typename TFrom, typename TTo>
concept IsConvertible = std::convertible_to<TFrom, TTo>;
template<typename TFrom, typename TTo>
concept CanStaticCast = requires(TFrom v) { static_cast<TTo>(v); };

/* Ptr */
template<typename T>
concept IsPtr = std::is_pointer_v<T>;
template<typename T>
concept IsNullPtr = IsSame<CVRemoved<T>, NullPtr>;

/* Inheritance */
template<typename TChild, typename TParent>
concept IsParent = std::derived_from<TChild, TParent>;
template<typename T0, typename T1>
concept IsFamily = IsParent<T0, T1> || IsParent<T1, T0>;

/* Bool */
template<typename T>
concept IsBool = IsSame<T, bool>;

/* Char */
template<typename T>
concept IsChar = IsSameAny<T, utfchar, widechar>;

/* Int */
template<typename T>
concept IsSignedInt = std::signed_integral<T> && !IsBool<T> && !IsChar<T>;
template<typename T>
concept IsUnsignedInt = std::unsigned_integral<T> && !IsBool<T> && !IsChar<T>;
template<typename T>
concept IsInt = IsSignedInt<T> || IsUnsignedInt<T>;

/* Floating */
template<typename T>
concept IsFloating = std::floating_point<T>;

/* Numeric */
template<typename T>
concept IsNumeric = IsInt<T> || IsFloating<T>;

/* Enum */
template<typename T>
concept IsEnum = std::is_enum_v<T>;


/* VARIABLES */
/* Val */
template<typename T>
constexpr T Val{};

/* Ptr */
template<typename T>
constexpr int32 PtrDepth = 0;
template<typename T>
constexpr int32 PtrDepth<T*> = PtrDepth<T> + 1;


/* FUNCTIONS */
#ifdef VERITAS_MSVC
/* Type */
template<typename T>
consteval UTFCharsView ToNameFrom()
{
    UTFCharsView funcSig = __FUNCSIG__;
    UTFCharsView funcName = __FUNCTION__;

    Size funcNamePos = funcSig.find(funcName);
    funcSig = funcSig.substr(funcNamePos + funcName.size());
    funcSig = funcSig.substr(funcSig.find('<') + 1);
    funcSig = funcSig.substr(0, funcSig.rfind('>'));

    return funcSig;
}
#endif

/* Ref */
template<typename T>
constexpr RefRemoved<T>&& Move(T&& v) { return static_cast<RefRemoved<T>&&>(v); }
template<typename T>
constexpr T&& Forward(RefRemoved<T>& v) { return static_cast<T&&>(v); }
template<typename T>
constexpr T&& Forward(RefRemoved<T>&& v) { return static_cast<T&&>(v); }

/* Char */
template<typename T> requires IsChar<T>
constexpr T ToLower(T v) { return v >= 'A' && v <= 'Z' ? v + ('a' - 'A') : v; }

/* Int */
template<typename T> requires IsSignedInt<T>
constexpr auto Abs(T v) { return static_cast<UnsignedInt<T>>(v >= 0 ? v : -v); }

/* Floating */
template<typename T> requires IsFloating<T>
constexpr T Abs(T v) { return v >= 0 ? v : -v; }

/* Numeric */
template<typename T> requires IsNumeric<T>
constexpr int32 Sign(T v) { return v >= 0 ? 1 : -1; }
template<typename T> requires IsNumeric<T>
constexpr T Min(T v0, T v1) { return v0 >= v1 ? v0 : v1; }
template<typename T> requires IsNumeric<T>
constexpr T Max(T v0, T v1) { return v0 >= v1 ? v1 : v0; }


/* OPERATORS */
template <typename T> requires IsEnum<T>
constexpr T& operator++(T& v) { return v = static_cast<T>(static_cast<int32>(v) + 1); }
template<typename T> requires IsEnum<T>
constexpr T& operator&=(T& t, int32 i) { return t = static_cast<T>(t & i); }
template<typename T> requires IsEnum<T>
constexpr T& operator^=(T& t, int32 i) { return t = static_cast<T>(t ^ i); }
template<typename T> requires IsEnum<T>
constexpr T& operator|=(T& t, int32 i) { return t = static_cast<T>(t | i); }
VERITAS_END