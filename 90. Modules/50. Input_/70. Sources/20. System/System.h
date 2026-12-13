/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/50. Vectors/Vector2.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Array.h>

/* Environment */
#include <90. Modules/50. Input_/70. Sources/90. Environment/_.h>


INPUT_BEGIN
/* TYPES */
enum KeyType
{
	None,

	/* System */
	Shift,
	Ctrl,
	Alt,
	Left,
	Right,

	/* Alphabet */
	W,
	A,
	S,
	D,

	/* F* */
	F1,
	F2,
	F3,
	F4,
	F5,
	F6,

	/* Mouse */
	LButton,
	RButton,

	Count = 256,
};

enum class InputState
{
	None,

	/* State */
	Down,
	Hold,
	Up,

	Count = 4,
};

class System
{
public:
	/* CYCLES */
	INPUT_API static void Update();


	/* UTILITIES */
	/* System */
	INPUT_API static void Reset();
	
	/* MousePos */
	INPUT_API static MATH::Vector2 GetMousePos();
	INPUT_API static void SetMousePos(MATH::Vector2 v);

	/* InputState */
	INPUT_API static InputState Get(KeyType v);
	INPUT_API static void Set(KeyType v0, InputState v1);


private:
	/* FIELDS */
	static MATH::Vector2 _mousePos;
	static DATA_STRUCTURES::Array<InputState, KeyType::Count> _states;
};
INPUT_END