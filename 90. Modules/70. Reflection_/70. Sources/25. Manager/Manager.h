/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Basic */
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>

/* Type */
#include <90. Modules/70. Reflection_/70. Sources/30. Type/Type.h>


REFLECTION_BEGIN
/* TYPES */
template<typename>
struct Definition
{
	static void Define(Type&) {}
};

class Manager
{
public:
	/* UTILITIES */
    /* Get */
    template<typename T>
    static SMART_PTRS::WeakPtr<Type> Get() { return Get(Name<T>()); }
    REFLECTION_API static SMART_PTRS::WeakPtr<Type> Get(STRINGS::Tag name);

    /* Add */
    template<typename T>
    static SMART_PTRS::WeakPtr<Type> Add()
    {
        auto type = add(Name<T>());
        Definition<T>::Define(*type.Get());
        return type;
    }
    PRI REFLECTION_API static SMART_PTRS::WeakPtr<Type> add(STRINGS::Tag name);


private:
	/* FIELDS */
	static DATA_STRUCTURES::HashMap<STRINGS::Tag, SMART_PTRS::UniquePtr<Type>> _types;
};
REFLECTION_END