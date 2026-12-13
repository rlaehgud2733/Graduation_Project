/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Tag */
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* Reflection */
#include <90. Modules/70. Reflection_/70. Sources/90. Environment/_.h>
#include <90. Modules/70. Reflection_/70. Sources/40. Datas/PtrData.h>


REFLECTION_BEGIN
/* TYPES */
class Property
{
public:
    /* CYCLES */
    virtual ~Property() = default;


    /* UTILITIES */
    /* Value */
    virtual void* GetAddress(void* owner) const = 0;
    
    /* Type */
    virtual STRINGS::Tag GetTypeName() const = 0;
    virtual PtrData IsPtr() const = 0;
};
REFLECTION_END