/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Hash/_.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>

/* StringInterning */
#include <90. Modules/80. StringInterning_/70. Sources/50. Registry/Registry.h>


/* TYPES */
STRINGS_BEGIN
class Tag
{
public:
    /* CYCLES */
    Tag(UTFCharsView v) : _index(Registry::intern(v)) {}
    Tag(const UTFString& s) : Tag(UTFCharsView{ s }) {}
    Tag(const utfchar* c) : Tag(UTFCharsView{ c }) {}


    /* REACTIONS */
    bool operator==(const Tag&) const = default;

    
    /* UTILITIES */
    auto GetView() const { return Registry::get(_index); }
    auto GetIndex() const { return _index; }


private:
    /* FIELDS */
    Index _index = -1;
};
STRINGS_END

HASH_BEGIN
template<>
struct Hasher<STRINGS::Tag>
{
    Code operator()(const STRINGS::Tag& t) const { return Hasher<Index>{}(t.GetIndex()); }
};
HASH_END