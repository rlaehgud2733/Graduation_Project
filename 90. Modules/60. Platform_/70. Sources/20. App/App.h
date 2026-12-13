/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Basic */
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Platform */
#include <90. Modules/60. Platform_/70. Sources/90. Environment/_.h>
#include <90. Modules/60. Platform_/70. Sources/60. Raws/50. Abstraction/Window.h>


PLATFORM_BEGIN
/* TYPES */
class App
{
public:
	/* UTILITIES */
	PLATFORM_API static SMART_PTRS::WeakPtr<Window> Find(const STRINGS::Tag& name);
	PLATFORM_API static SMART_PTRS::WeakPtr<Window> Register(const WindowDesc& w);


private:
	/* FIELDS */
	static DATA_STRUCTURES::HashMap<STRINGS::Tag, SMART_PTRS::UniquePtr<Window>> _windows;
};
PLATFORM_END