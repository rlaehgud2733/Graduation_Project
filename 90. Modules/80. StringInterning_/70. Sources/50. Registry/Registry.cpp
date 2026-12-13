/* INCLUDES */
/* Basic */
#include "Registry.h"

/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>

/* DataStructures */
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Deque.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>


STRINGS_BEGIN
/* UTILITIES */
UTFCharsView Registry::get(Index i)
{
	return _strings[i];
}
Index Registry::intern(UTFCharsView v)
{
    auto it = _views.find(v);
    if (it != _views.end())
        return it->second;

    Index i = static_cast<Index>(_strings.size());
    _views.emplace(_strings.emplace_back(v), i);
    return i;
}


/* FIELDS */
DATA_STRUCTURES::HashMap<UTFCharsView, Index> Registry::_views;
DATA_STRUCTURES::Deque<STRINGS::UTFString> Registry::_strings;
STRINGS_END