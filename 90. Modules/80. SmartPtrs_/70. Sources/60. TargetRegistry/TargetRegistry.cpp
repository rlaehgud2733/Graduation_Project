/* INCLUDES */
#include "TargetRegistry.h"
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/90. Environment/_.h>


SMART_PTRS_BEGIN
/* DECLARATIONS */
class CountBlock;


/* UTILITIES */
/* Retrieval */
bool TargetRegistry::IsExist(void* target) { return _countBlocks.contains(target); }
CountBlock* TargetRegistry::get(void* target) { return DATA_STRUCTURES::Lookup(_countBlocks, target); }

/* Modification */
void TargetRegistry::remove(void* target) { _countBlocks.erase(target); }
void TargetRegistry::add(void* target, CountBlock* c) { _countBlocks[target] = c; }


/* FIELDS */
DATA_STRUCTURES::HashMap<void*, CountBlock*> TargetRegistry::_countBlocks;
SMART_PTRS_END