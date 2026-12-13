/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>
#include <90. Modules/70. Reflection_/70. Sources/90. Environment/_.h>


REFLECTION_BEGIN
/* TYPES */
struct PtrData
{
    /* CYCLES */
    PtrData(STRINGS::Tag pointeeName, int32 depth) : _PointeeName(Move(pointeeName)), _Depth(depth) {}


    /* REACTIONS */
	operator bool() const { return _Depth > 0; }


    /* FIELDS */
    const STRINGS::Tag _PointeeName;
	const int32 _Depth;
};
REFLECTION_END