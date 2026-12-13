#pragma once

#include "FiniteState.h"

ENGINE_BEGIN
class EnemyDeadFiniteState : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	bool CanExecute() override;

	void Enter() override;

	void ForceStop() override;

	void Update() override;

private:
	double _timer;

	bool _isInvisible;

};
ENGINE_END