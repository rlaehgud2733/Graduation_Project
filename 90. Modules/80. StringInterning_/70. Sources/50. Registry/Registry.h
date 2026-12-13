/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>

/* DataStructures */
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Deque.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>

/* StringInterning */
#include <90. Modules/80. StringInterning_/70. Sources/90. Environment/_.h>


STRINGS_BEGIN
/* TYPES */
class Registry
{
    /* OTHERS */
    friend class Tag;


    /* UTILITIES */
    STRING_INTERNING_API static UTFCharsView get(Index i);
    STRING_INTERNING_API static Index intern(UTFCharsView v);


    /* FIELDS */
    static DATA_STRUCTURES::HashMap<UTFCharsView, Index> _views;
    static DATA_STRUCTURES::Deque<STRINGS::UTFString> _strings;
};
STRINGS_END