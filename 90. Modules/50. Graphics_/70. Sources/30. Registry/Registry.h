/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashMap.h>

/* Tag */
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Reflection */
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

/* Graphics */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#include <90. Modules/50. Graphics_/70. Sources/80. Obj/Obj.h>


GRAPHICS_BEGIN
/* TYPES */
class Registry
{
public:
	/* CYCLES */
	static void Shutdown()
	{
		_objs.clear();
	}


	/* UTILITIES */
	/* Find */
	template<typename T> requires IsParent<T, Obj>
	static SMART_PTRS::WeakPtr<T> Find(STRINGS::Tag name)
	{
		auto objBundleIt = _objs.find(REFLECTION::Name<T>());

		if (objBundleIt == _objs.end())
			return nullptr;

		return SMART_PTRS::WeakPtrConvertor::Convert<T>(DATA_STRUCTURES::Lookup<SMART_PTRS::WeakPtr<Obj>>(objBundleIt->second, name));
	}

	/* Registration */
	template<typename T> requires IsParent<T, Obj>
	static void Unregister(STRINGS::Tag name)
	{
		auto objBundleIt = _objs.find(REFLECTION::Name<T>());

		if (objBundleIt == _objs.end())
			return;

		objBundleIt->second.erase(name);
	}
	template<typename T, typename ...TArgs> requires IsParent<T, Obj>
	static SMART_PTRS::WeakPtr<T> Register(STRINGS::Tag name, TArgs&&... a)
	{
		auto& objs = _objs.try_emplace(REFLECTION::Name<T>()).first->second;
		auto& obj = DATA_STRUCTURES::Emplace<SMART_PTRS::UniquePtr<T>>(objs, Move(name), Val<OverloadTag>, Forward<TArgs>(a)...);
		return SMART_PTRS::WeakPtrConvertor::Convert<T>(obj);
	}


private:
	/* FIELDS */
	GRAPHICS_API static DATA_STRUCTURES::HashMap<STRINGS::Tag, DATA_STRUCTURES::HashMap<STRINGS::Tag, SMART_PTRS::UniquePtr<Obj>>> _objs;
};
GRAPHICS_END