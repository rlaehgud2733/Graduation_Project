#pragma once

#include "16. Client/FiniteState.h"

ENGINE_BEGIN
class EnemyIdleFiniteState : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	void Update() override;

	void Stop() override;

private:
	double _timer;

};
ENGINE_END