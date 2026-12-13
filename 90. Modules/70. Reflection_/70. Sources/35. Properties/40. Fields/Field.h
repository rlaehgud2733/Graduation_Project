/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Primitive */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* Reflection */
#include <90. Modules/70. Reflection_/70. Sources/90. Environment/_.h>
#include <90. Modules/70. Reflection_/70. Sources/35. Properties/Property.h>


REFLECTION_BEGIN
/* TYPES */
template<typename TFieldPtr>
struct FieldDefinition
{
    /* OTHERS */
    static_assert(AlwaysFalse<TFieldPtr>, "Unsupported member pointer type.");


    /* TYPEDEFS */
    using Type = NullPtr;


    /* UTILITIES */
    static void* Access(TFieldPtr ptr, void* owner) { return nullptr; }
};

template<typename T, typename TOwner>
struct FieldDefinition<T TOwner::*>
{
    /* TYPEDEFS */
    using Type = T;
    using Owner = TOwner;


    /* UTILITIES */
    static void* Access(T TOwner::* ptr, void* owner) { return &(static_cast<TOwner*>(owner)->*ptr); }
};

template<typename T, typename TOwner>
struct FieldDefinition<T* (TOwner::*)()>
{
    /* TYPEDEFS */
    using Type = T;
    using Owner = TOwner;


    /* UTILITIES */
    static void* Access(T* (TOwner::* ptr)(), void* owner) { return (static_cast<TOwner*>(owner)->*ptr)(); }
};

template<typename TFieldPtr>
class Field : public Property
{
    /* TYPEDEFS */
    using Definition = FieldDefinition<TFieldPtr>;
    using Type = Definition::Type;


public:
    /* CYCLES */
    Field(TFieldPtr ptr) : _ptr(ptr) { }


    /* UTILITIES */
    /* Value */
    void* GetAddress(void* owner) const override { return Definition::Access(_ptr, owner); }
    
    /* Type */
    STRINGS::Tag GetTypeName() const override { return Name<Type>(); }
    PtrData IsPtr() const override { return { Name<Type>(), PtrDepth<Type> }; }


private:
    /* FIELDS */
    TFieldPtr _ptr;
};
REFLECTION_END