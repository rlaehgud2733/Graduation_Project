/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/90. Environment/_.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/70. CountBlock/CountBlock.h>


SMART_PTRS_BEGIN
/* DECLARATIONS */
class CountBlock;


/* TYPES */
class TargetRegistry
{
    /* OTHERS */
    template<typename T0>
    friend class WeakPtr;
    template<typename T0, typename T1>
    friend class StrongPtr;


public:
	/* UTILITIES */
    /* Retrieval */
    SMART_PTRS_API static bool IsExist(void* target);
    PRI SMART_PTRS_API static CountBlock* get(void* target);

private:
    /* Modification */
    SMART_PTRS_API static void remove(void* target);
    SMART_PTRS_API static void add(void* target, CountBlock* c);


	/* FIELDS */
	static DATA_STRUCTURES::HashMap<void*, CountBlock*> _countBlocks;
};
SMART_PTRS_END