/* INCLUDES */
/* Basic */
#include "../System.h"

/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/50. Math/50. Vectors/Vector2.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Array.h>

/* Environment */
#include <90. Modules/50. Input_/70. Sources/90. Environment/_.h>


INPUT_BEGIN
/* CYCLES */
void System::Update()
{
    for (KeyType i = KeyType::None; i < KeyType::Count; ++i)
    {
        if (_states[i] == InputState::Down) Set(i, InputState::Hold);
        else if (_states[i] == InputState::Up) Set(i, InputState::None);
    }
}


/* UTILITIES */
/* System */
void System::Reset()
{
    for (KeyType i = KeyType::None; i < KeyType::Count; ++i)
    {
        auto state = _states[i];
        Set(i, state == InputState::Down || state == InputState::Hold ? InputState::Up : InputState::None);
    }

    SetMousePos(MATH::Vector2::Zero);
}

/* MousePos */
MATH::Vector2 System::GetMousePos() { return _mousePos; }
void System::SetMousePos(MATH::Vector2 v) { _mousePos = v; }

/* InputState */
InputState System::Get(KeyType v) { return _states[v]; }
void System::Set(KeyType v0, InputState v1) { _states[v0] = v1; }


/* FIELDS */
MATH::Vector2 System::_mousePos;
DATA_STRUCTURES::Array<InputState, KeyType::Count> System::_states;
INPUT_END