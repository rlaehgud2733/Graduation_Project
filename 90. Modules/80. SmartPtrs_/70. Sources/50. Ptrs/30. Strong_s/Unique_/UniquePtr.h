/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Hash/_.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/90. Environment/_.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/StrongPtr.h>


SMART_PTRS_BEGIN
/* TYPES */
template<typename TTarget, typename TTargetDeleter = ALLOCATION::DefaultDeleter>
class UniquePtr : public StrongPtr<TTarget, TTargetDeleter>
{
public:
	/* CYCLES */
    /* Construction */
	UniquePtr() = default;
    UniquePtr(NullPtr) {}
    template<typename TOtherTarget> requires IsConvertible<TOtherTarget*, TTarget*>
    UniquePtr(TOtherTarget* o) { this->CreateConnection(o); }
    template<typename ...TTargetArgs>
    UniquePtr(OverloadTag, TTargetArgs&&... a) : UniquePtr(new TTarget{ Forward<TTargetArgs>(a)... }) {}
	UniquePtr(const UniquePtr&) = delete;

    /* Move Construction */
    UniquePtr(UniquePtr&& u) { this->Take(Move(u)); }
    template<typename TOther> requires IsConvertible<TOther*, TTarget*>
    UniquePtr(UniquePtr<TOther>&& u) { this->Take(Move(u)); }

	/* Destruction */
	~UniquePtr() { this->Disconnect(); }


    /* REACTIONS */
    /* Assignment */
    UniquePtr& operator=(NullPtr)
    {
        this->Disconnect();
        return *this;
    }
    template<typename TOtherTarget> requires IsConvertible<TOtherTarget*, TTarget*>
    UniquePtr& operator=(TOtherTarget* o)
    {
        this->Disconnect();
        this->CreateConnection(o);
        return *this;
    }
    UniquePtr& operator=(const UniquePtr&) = delete;

    /* Move Assignment */
    UniquePtr& operator=(UniquePtr&& u) noexcept
    {
        this->Disconnect();
        this->Take(Move(u));
        return *this;
    }
    template<typename TOther> requires IsConvertible<TOther*, TTarget*>
    UniquePtr& operator=(UniquePtr<TOther>&& u) noexcept
    {
        this->Disconnect();
        this->Take(Move(u));
        return *this;
    }
};
SMART_PTRS_END

HASH_BEGIN
template<typename T>
struct Hasher<SMART_PTRS::UniquePtr<T>>
{
    Code operator()(const SMART_PTRS::UniquePtr<T>& u) const { return Hasher<const T*>{}(u.Get()); }
};
HASH_END