/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Pair */
#include <90. Modules/90. Foundation_/70. Sources/50. Tuples/50. _s/Pair.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/SmartPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>

/* Reflection */
#include <90. Modules/70. Reflection_/70. Sources/30. Type/Type.h>
#include <90. Modules/70. Reflection_/70. Sources/25. Manager/Manager.h>


REFLECTION_BEGIN
/* TYPES */
template<typename T0, typename T1>
struct Definition<TUPLES::Pair<T0, T1>>
{
	static void Define(Type& type)
	{
		Manager::Add<T0>();
		Manager::Add<T1>();

		type.AddField("First", &TUPLES::Pair<T0, T1>::first);
		type.AddField("Second", &TUPLES::Pair<T0, T1>::second);
	}
};

template<typename T>
struct Definition<SMART_PTRS::SmartPtr<T>>
{
	static void Define(Type& type)
	{
        type.AddField("Pointer", static_cast<T* (SMART_PTRS::SmartPtr<T>::*)()>(&SMART_PTRS::SmartPtr<T>::Get));
	}
};

template<typename T>
struct Definition<SMART_PTRS::WeakPtr<T>>
{
	static void Define(Type& type)
	{
        Definition<SMART_PTRS::SmartPtr<T>>::Define(type);
	}
};
REFLECTION_END