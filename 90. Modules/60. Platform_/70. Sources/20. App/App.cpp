/* INCLUDES */
/* Basic */
#include "App.h"
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Platform */
#include <90. Environment/_.h>
#include <60. Raws/50. Abstraction/Window.h>


PLATFORM_BEGIN
/* UTILITIES */
SMART_PTRS::WeakPtr<Window> App::Find(const STRINGS::Tag& name)
{
	return DATA_STRUCTURES::Lookup<SMART_PTRS::WeakPtr<Window>>(_windows, name);
}
SMART_PTRS::WeakPtr<Window> App::Register(const WindowDesc& w)
{
	return _windows.try_emplace(w._Name, Val<OverloadTag>, w).first->second;
}


/* FIELDS */
DATA_STRUCTURES::HashMap<STRINGS::Tag, SMART_PTRS::UniquePtr<Window>> App::_windows;
PLATFORM_END