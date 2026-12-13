#pragma once

#include "FiniteState.h"

ENGINE_BEGIN
enum class JumpState
{
	Ground,
	Air,
};

class PlayerJumpState : public FiniteState
{
private:
	using SuperType = FiniteState;

public:
	bool CanExecute() override;

	void Enter() override;

	void Stop() override;

	void Update() override;

private:
	float _force = 1000.f;

	JumpState _state = JumpState::Ground;

};
ENGINE_END