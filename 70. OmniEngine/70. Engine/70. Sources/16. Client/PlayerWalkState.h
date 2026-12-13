#pragma once

#include "FiniteState.h"

ENGINE_BEGIN
class PlayerWalkState : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	bool CanExecute() override;
	
	void Enter() override;

	void Stop() override;

	void Update() override;
	
private:
	float _speed = 200.f;

};
ENGINE_END