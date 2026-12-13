#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>

ENGINE_BEGIN
class FiniteStateMachine;

class FiniteState
{
public:
	FiniteState();

	virtual ~FiniteState();

public:
	virtual bool CanExecute()
	{
		return !_isUpdating;
	}

	virtual void Enter() { _isUpdating = true; _isExit = false; }

	virtual void Stop() { _isUpdating = false; _isExit = true; }

	virtual void ForceStop() { Stop(); }

	virtual void Update();

	virtual void Init(SMART_PTRS::WeakPtr<FiniteStateMachine> owner);

	void SetName(STRINGS::UTFString name) { _name = move(name); }

public:
	SMART_PTRS::WeakPtr<FiniteStateMachine> _owner;

	bool _isUpdating = false;

	bool _isExit = true;

	STRINGS::UTFString _name;

};
ENGINE_END