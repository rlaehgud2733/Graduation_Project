#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include "FiniteState.h"

ENGINE_BEGIN
class PlayerAttackFiniteState : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	bool CanExecute() override;

	void Enter() override;

	void Stop() override;

	void Update() override;

private:
	float _attackDist = 50;

	float _timer;

};
ENGINE_END