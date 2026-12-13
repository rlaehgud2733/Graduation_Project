/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Primitives */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/90. Environment/_.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/70. CountBlock/CountBlock.h>


SMART_PTRS_BEGIN
/* TYPES */
class SmartPtrBase
{
    /* OTHERS */
	/* Friend */
	template<typename T0>
	friend class WeakPtr;
	template<typename T0, typename T1>
	friend class StrongPtr;

	/* Lifecycle */
	PRO BASIC_LIFECYCLE(SmartPtrBase)


public:
    /* REACTIONS */
	operator bool() const { return _Block && _Block->_Strongs > 0; }
	friend bool operator==(const SmartPtrBase& s0, const SmartPtrBase& s1) { return s0._Block == s1._Block; }


protected:
    /* FIELDS */
	CountBlock* _Block = nullptr;
};

template<typename TTarget> requires (!IsSameAny<TTarget, NullPtr, void>)
class SmartPtr : public SmartPtrBase
{
	/* OTHERS */
	/* Friend */
	template<typename T0>
	friend class WeakPtr;
	template<typename T0, typename T1>
	friend class StrongPtr;

	/* Lifecycle */
	PRO BASIC_LIFECYCLE(SmartPtr)


public:
	/* REACTIONS */
	bool operator==(void const* otherTarget) const { return otherTarget == _Target; }


	/* UTILITIES */
	/* Target Address */
	TTarget const* const* GetAddress() const { return this->operator bool() ? &_Target : nullptr; }
	TTarget* const* GetAddress() { return this->operator bool() ? &_Target : nullptr; }

	/* Target Access */
	TTarget const* operator->() const { return Get(); }
	TTarget* operator->() { return Get(); }

	/* Target */
	TTarget const* Get() const { return this->operator bool() ? _Target : nullptr; }
	TTarget* Get() { return this->operator bool() ? _Target : nullptr; }


protected:
	/* FIELDS */
	TTarget* _Target = nullptr;
};
SMART_PTRS_END