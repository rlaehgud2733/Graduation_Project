#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Tuples/50. _s/Pair.h>

ENGINE_BEGIN
class FiniteState;
class FiniteStateMachine : public Component
{
public:
	FiniteStateMachine();

	virtual ~FiniteStateMachine();

public:
	virtual void Update() override;

	virtual void ForceChange(int32 state);

protected:
	DATA_STRUCTURES::ArrayList<TUPLES::Pair<int32, SMART_PTRS::UniquePtr<FiniteState>>> _finiteStatePairs;

	TUPLES::Pair<int32, SMART_PTRS::WeakPtr<FiniteState>> _currentFiniteState;

};
ENGINE_END