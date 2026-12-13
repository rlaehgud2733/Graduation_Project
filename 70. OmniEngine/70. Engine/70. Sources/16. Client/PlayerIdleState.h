#pragma once

#include "FiniteState.h"

ENGINE_BEGIN
class PlayerIdleState : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	bool CanExecute() override;

	void ForceStop() override;

};
ENGINE_END