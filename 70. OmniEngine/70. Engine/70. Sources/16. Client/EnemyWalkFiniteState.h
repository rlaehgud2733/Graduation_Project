#pragma once

#include "16. Client/FiniteState.h"

ENGINE_BEGIN
class EnemyWalkFiniteState : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	bool CanExecute() override;

	void Stop() override;

	void Update() override;

private:
	double _timer;

	float _speed = 180.f;

	int32 _dir = 1;

};
ENGINE_END