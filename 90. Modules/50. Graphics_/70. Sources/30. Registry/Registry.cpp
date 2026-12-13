/* INCLUDES */
#include "Registry.h"
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>
#include <90. Environment/_.h>


GRAPHICS_BEGIN
/* FIELDS */
DATA_STRUCTURES::HashMap<STRINGS::Tag, DATA_STRUCTURES::HashMap<STRINGS::Tag, SMART_PTRS::UniquePtr<Obj>>> Registry::_objs;
GRAPHICS_END