#pragma once

#include "FiniteState.h"

ENGINE_BEGIN
class PlayerSkillFiniteStaet : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	bool CanExecute() override;

	void Enter() override;

	void Stop() override;

	void Update() override;

private:
	float _timer;

};
ENGINE_END