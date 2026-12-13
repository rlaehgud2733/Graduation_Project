#pragma once

#include "FiniteStateMachine.h"

ENGINE_BEGIN
class Player : public FiniteStateMachine
{
public:
	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<Player>();
	}

	virtual void Awake() override;

};
ENGINE_END