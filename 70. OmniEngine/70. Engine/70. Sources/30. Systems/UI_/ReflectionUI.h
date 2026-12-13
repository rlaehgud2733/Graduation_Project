#pragma once

#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>
#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Hash/_.h>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

REFLECTION_BEGIN
static float _intDragSpd = 1.0f;

static VERITAS::int32 _intMin = -999999;

static VERITAS::int32 _intMax = 999999;

static float _floatDragSpd = 0.1f;

static float _floatMin = -999999;

static float _floatMax = 999999;

static bool InputInt(STRINGS::Tag label, void* ptr)
{
    return ImGui::DragInt(label.GetView().data(), static_cast<VERITAS::int32*>(ptr), _intDragSpd, _intMin, _intMax);
}

static bool InputFloat(STRINGS::Tag label, void* ptr)
{
    return ImGui::DragFloat(label.GetView().data(), static_cast<float*>(ptr), _floatDragSpd, _floatMin, _floatMax);
}

static bool InputStr(STRINGS::Tag label, void* ptr)
{
    return ImGui::InputText(label.GetView().data(), static_cast<STRINGS::UTFString*>(ptr));
}

static bool InputV3(STRINGS::Tag label, void* ptr)
{
    MATH::Vector3* Vector3Ptr = static_cast<MATH::Vector3*>(ptr);

    float v3Arr[3] = { Vector3Ptr->x, Vector3Ptr->y, Vector3Ptr->z };

    bool isInputed = ImGui::DragFloat3(label.GetView().data(), v3Arr, _floatDragSpd, _floatMin, _floatMax);
    Vector3Ptr->x = v3Arr[0];
    Vector3Ptr->y = v3Arr[1];
    Vector3Ptr->z = v3Arr[2];
    return isInputed;
}

static bool InputV2(STRINGS::Tag label, void* ptr)
{
    MATH::Vector2* Vector3Ptr = static_cast<MATH::Vector2*>(ptr);

    float v3Arr[2] = { Vector3Ptr->x, Vector3Ptr->y };

    bool isInputed = ImGui::DragFloat2(label.GetView().data(), v3Arr, _floatDragSpd, _floatMin, _floatMax);
    Vector3Ptr->x = v3Arr[0];
    Vector3Ptr->y = v3Arr[1];
    return isInputed;
}

static DATA_STRUCTURES::HashMap<STRINGS::Tag, bool(*)(STRINGS::Tag, void*)> InputFuncs
{
    { REFLECTION::Name<VERITAS::int32>(), InputInt},
    { REFLECTION::Name<float>(), InputFloat},
    { REFLECTION::Name<STRINGS::UTFString>(), InputStr},
    { REFLECTION::Name<MATH::Vector3>(), InputV3 },
    { REFLECTION::Name<MATH::Vector2>(), InputV2 },
};
REFLECTION_END