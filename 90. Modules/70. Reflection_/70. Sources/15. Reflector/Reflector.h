/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* Tag */
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* WeakPtr */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>

/* Reflection */
#include <90. Modules/70. Reflection_/70. Sources/90. Environment/_.h>
#include <90. Modules/70. Reflection_/70. Sources/35. Properties/40. Fields/Field.h>
#include <90. Modules/70. Reflection_/70. Sources/25. Manager/Manager.h>
#include <90. Modules/70. Reflection_/70. Sources/30. Type/Type.h>


REFLECTION_BEGIN
/* TYPES */
class Reflector
{
public:
    template<typename TMemberPtr>
    static bool ReflectField(STRINGS::Tag name, TMemberPtr ptr)
    {
        using Type = FieldDefinition<TMemberPtr>::Type;
        using Owner = FieldDefinition<TMemberPtr>::Owner;

        ReflectType<Type>();

        ASSERT((Manager::Get<Owner>()->AddField(Move(name), ptr)));

        return true;
    }
    template<typename T, typename TParent = NullPtr>
    static SMART_PTRS::WeakPtr<Type> ReflectType()
    {
        auto type = Manager::Add<T>();
        ASSERT_DEBUG(type);

        if constexpr (!IsNullPtr<TParent>)
        {
            type->SetParent(Manager::Add<TParent>());
            ASSERT_DEBUG(type->GetParent());
        }

        return type;
    }
};
REFLECTION_END


/* DEFINES */
/* TODO: 추후 빌드 툴을 만들어 이렇게 static 변수를 생성하지 않더라도 Reflection 등록이 가능하도록 변경. */
#define REFLECT_TOP(Type) using Owner = Type; static inline bool _is##Type##Reflected = bool{ REFLECTION::Reflector::ReflectType<Type>() };
#define REFLECT_TYPE(Type, ParentType) using Owner = Type; static inline bool _is##Type##Reflected = bool{ REFLECTION::Reflector::ReflectType<Type, ParentType>() };
#define REFLECT_FIELD(Variable) static inline bool _is##Variable##Reflected = bool{ REFLECTION::Reflector::ReflectField(#Variable, &Owner::Variable) };