/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>

/* Reflection */
#include <90. Modules/70. Reflection_/70. Sources/90. Environment/_.h>
#include <90. Modules/70. Reflection_/70. Sources/35. Properties/Property.h>
#include <90. Modules/70. Reflection_/70. Sources/35. Properties/40. Fields/Field.h>


REFLECTION_BEGIN
/* TYPES */
class Type
{
public:
    /* CYCLES */
    Type(STRINGS::Tag name) : _name(Move(name)) {}


	/* UTILITIES */
    /* Name */
    auto& GetName() const { return _name; }

    /* Parent */
    auto& GetParent() const { return _parent; }
    void SetParent(SMART_PTRS::WeakPtr<Type> p) { _parent = Move(p); }

    /* Field */
    template<typename TFieldPtr>
    SMART_PTRS::WeakPtr<Property> AddField(STRINGS::Tag name, TFieldPtr f)
    {
        return DATA_STRUCTURES::Emplace<SMART_PTRS::UniquePtr<Field<TFieldPtr>>>(_fields, name, Val<OverloadTag>, f);
    }
    SMART_PTRS::WeakPtr<Property> GetField(STRINGS::Tag name) const
    {
        return DATA_STRUCTURES::Lookup<SMART_PTRS::WeakPtr<Property>>(_fields, name);
    }
    
    /* Fields */
    auto& GetFields() const { return _fields; }


private:
	/* FIELDS */
    STRINGS::Tag _name;
	SMART_PTRS::WeakPtr<Type> _parent;
    DATA_STRUCTURES::HashMap<STRINGS::Tag, SMART_PTRS::UniquePtr<Property>> _fields;
};
REFLECTION_END