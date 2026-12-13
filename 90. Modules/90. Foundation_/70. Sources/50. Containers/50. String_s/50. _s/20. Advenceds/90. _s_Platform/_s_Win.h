#ifdef VERITAS_WIN
/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <windows.h>

/* Strings */
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/90. Environment/_.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/50. _s/90. Basics/_s.h>


STRINGS_BEGIN
/* FUNCTIONS */
inline WideString ToWide(const UTFString& v)
{
    auto utfAddress = v.data();
    auto utfSize = static_cast<int32>(v.size());

    auto wideSize = MultiByteToWideChar(CP_UTF8, 0, utfAddress, utfSize, nullptr, 0);
    WideString result(wideSize, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utfAddress, utfSize, result.data(), wideSize);

    return result;
}
inline UTFString ToUTF(const WideString& v)
{
    auto wideAddress = v.data();
    auto wideSize = static_cast<int32>(v.size());

    auto utfSize = WideCharToMultiByte(CP_UTF8, 0, wideAddress, wideSize, nullptr, 0, nullptr, nullptr);
    UTFString result(utfSize, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wideAddress, wideSize, result.data(), utfSize, nullptr, nullptr);

    return result;
}
STRINGS_END
#endif