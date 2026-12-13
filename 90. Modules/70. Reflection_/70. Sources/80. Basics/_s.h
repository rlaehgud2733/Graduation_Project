/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>
#include <90. Modules/70. Reflection_/70. Sources/90. Environment/_.h>


REFLECTION_BEGIN
/* FUNCTIONS */
template<typename T>
STRINGS::Tag ToNomalizedNameFrom()
{
    UTFCharsView name = ToNameFrom<T>();

    constexpr UTFCharsView prefixes[] =
    {
        "class ",
        "struct ",
        "enum ",
        "union "
    };

    STRINGS::UTFString normalized;
    normalized.reserve(name.size());

    for (Size i = 0; i < name.size();)
    {
        bool found = false;

        for (const auto& prefix : prefixes)
        {
            if (name.substr(i).starts_with(prefix))
            {
                i += prefix.size();
                found = true;
                break;
            }
        }

        if (!found)
            normalized += name[i++];
    }

    return normalized;
}
template<typename T>
STRINGS::Tag Name()
{
    static STRINGS::Tag name{ ToNomalizedNameFrom<T>() };
    return name;
}
REFLECTION_END