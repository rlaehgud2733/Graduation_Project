/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Hash/_.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/90. Environment/_.h>

/* CountBlock */
#include <90. Modules/80. SmartPtrs_/70. Sources/70. CountBlock/CountBlock.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/60. TargetRegistry/TargetRegistry.h>

/* SmartPtr */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/SmartPtr.h>


SMART_PTRS_BEGIN
/* TYPES */
template<typename TTarget>
class WeakPtr : public SmartPtr<TTarget>
{
    /* OTHERS */
    friend struct WeakPtrConvertor;


public:
    /* CYCLES */
    /* Construction */
    WeakPtr() = default;
    WeakPtr(NullPtr) {}
    template<typename TOtherTarget> requires IsConvertible<TOtherTarget*, TTarget*>
    WeakPtr(TOtherTarget* o) { Connect(TargetRegistry::get(o), o); }

    /* Copy Construction */
    WeakPtr(const WeakPtr& other) { Connect(other); }
    template<typename TOther> requires IsConvertible<TOther*, TTarget*>
    WeakPtr(const SmartPtr<TOther>& s) { Connect(s); }

    /* Move Construction */
    WeakPtr(WeakPtr&& other) noexcept { Take(Move(other)); }
    template<typename TOther> requires IsConvertible<TOther*, TTarget*>
    WeakPtr(WeakPtr<TOther>&& w) { Take(Move(w)); }

    /* Destruction */
    ~WeakPtr() { Disconnect(); }


    /* REACTIONS */
    /* Assignment */
    WeakPtr& operator=(NullPtr)
    {
        Disconnect();
        return *this;
    }

    /* Copy Assignment */
    WeakPtr& operator=(const WeakPtr& other)
    {
        Disconnect();
        Connect(other);
        return *this;
    }
    template<typename TOther> requires IsConvertible<TOther*, TTarget*>
    WeakPtr& operator=(const SmartPtr<TOther>& s)
    {
        Disconnect();
        Connect(s);
        return *this;
    }

    /* Move Assignment */
    WeakPtr& operator=(WeakPtr&& other)
    {
        Disconnect();
        Take(Move(other));
        return *this;
    }
	template<typename TOther> requires IsConvertible<TOther*, TTarget*>
	WeakPtr& operator=(WeakPtr<TOther>&& w)
	{
        Disconnect();
        Take(Move(w));
		return *this;
	}


private:
    /* UTILITIES */
    /* Take */
    template<typename TOther> requires CanStaticCast<TOther*, TTarget*>
    void Take(const WeakPtr<TOther>& w)
    {
        Disconnect();
        Connect(w);
    }
    
    /* Disconnect */
    void Disconnect()
    {
        if (!this->_Block)
            return;

        this->_Target = nullptr;

        if (--this->_Block->_Weaks == 0 && this->_Block->_Strongs == 0)
            delete this->_Block;
        this->_Block = nullptr;
    }

    /* Connect */
    template<typename TOther> requires CanStaticCast<TOther*, TTarget*>
    void Connect(const SmartPtr<TOther>& s)
    {
        Connect(s._Block, s._Target);
    }
    template<typename TOtherTarget> requires CanStaticCast<TOtherTarget*, TTarget*>
    void Connect(CountBlock* c, TOtherTarget* o)
    {
        if (this->_Block = c)
        {
            ++this->_Block->_Weaks;
            this->_Target = static_cast<TTarget*>(o);
        }
    }
};

struct WeakPtrConvertor
{
    template<typename TTo, typename TFrom> requires CanStaticCast<TFrom*, TTo*>
    static WeakPtr<TTo> Convert(const SmartPtr<TFrom>& s)
    {
        WeakPtr<TTo> to;
        to.Connect(s);
        return to;
    }
};
SMART_PTRS_END

HASH_BEGIN
template<typename T>
struct Hasher<SMART_PTRS::WeakPtr<T>>
{
    Code operator()(const SMART_PTRS::WeakPtr<T>& w) const { return Hasher<const T*>()(w.Get()); }
};
HASH_END