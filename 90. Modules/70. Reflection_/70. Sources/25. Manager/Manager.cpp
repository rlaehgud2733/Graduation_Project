/* INCLUDES */
/* Basic */
#include "Manager.h"
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Type */
#include <90. Modules/70. Reflection_/70. Sources/30. Type/Type.h>


REFLECTION_BEGIN
/* UTILITIES */
SMART_PTRS::WeakPtr<Type> Manager::Get(STRINGS::Tag name) { return DATA_STRUCTURES::Lookup<SMART_PTRS::WeakPtr<Type>>(_types, name); }
SMART_PTRS::WeakPtr<Type> Manager::add(STRINGS::Tag name) { return _types.try_emplace(name, Val<OverloadTag>, name).first->second; }


/* FIELDS */
DATA_STRUCTURES::HashMap<STRINGS::Tag, SMART_PTRS::UniquePtr<Type>> Manager::_types;
REFLECTION_END