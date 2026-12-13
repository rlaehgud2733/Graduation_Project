/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Primitives */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/90. Environment/_.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/SmartPtr.h>

/* CountBlock */
#include <90. Modules/80. SmartPtrs_/70. Sources/70. CountBlock/CountBlock.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/60. TargetRegistry/TargetRegistry.h>


SMART_PTRS_BEGIN
/* TYPES */
template<typename TTarget, typename TTargetDeleter>
class StrongPtr : public SmartPtr<TTarget>
{
protected:
    /* OTHERS */
    BASIC_LIFECYCLE(StrongPtr)


    /* UTILITIES */
    /* Take */
    template<typename TFrom> requires CanStaticCast<TFrom*, TTarget*>
    void Take(const StrongPtr<TFrom, TTargetDeleter>& s)
    {
        Disconnect();
        Connect(s._Block, s._Target);
    }
    
    /* Disconnect */
    void Disconnect()
    {
        if (!this->_Block)
            return;

        if (--this->_Block->_Strongs == 0)
        {
            SMART_PTRS::TargetRegistry::remove(this->_Target);
			TTargetDeleter::Delete(this->_Target);

            if (this->_Block->_Weaks == 0)
                delete this->_Block;
        }

        this->_Target = nullptr;
        this->_Block = nullptr;
    }
    
    /* Connect */
    template<typename TOther> requires CanStaticCast<TOther*, TTarget*>
    void Connect(const StrongPtr<TOther, TTargetDeleter>& s)
    {
        Connect(s._Block, s._Target);
    }
    template<typename TOtherTarget> requires CanStaticCast<TOtherTarget*, TTarget*>
    void Connect(CountBlock* c, TOtherTarget* o)
    {
        if (this->_Block = c)
        {
            ++this->_Block->_Strongs;
            this->_Target = o;
        }
    }

    /* Connection */
    template<typename TOtherTarget> requires IsConvertible<TOtherTarget*, TTarget*>
    void CreateConnection(TOtherTarget* o)
    {
        if (!o || SMART_PTRS::TargetRegistry::IsExist(o))
            return;

        this->_Block = new CountBlock;
        this->_Target = o;
        SMART_PTRS::TargetRegistry::add(o, this->_Block);
    }
};
SMART_PTRS_END