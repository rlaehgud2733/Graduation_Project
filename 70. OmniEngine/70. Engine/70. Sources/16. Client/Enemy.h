#pragma once

#include "FiniteStateMachine.h"
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN
class Enemy : public FiniteStateMachine
{
public:
	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<Enemy>();
	}

	virtual void Awake() override;

	void Damaged();

	void SetDamaged(bool isDamaged) { _isDamaged = isDamaged; }

	bool IsDamaged() { return _isDamaged; }

private:
	bool _isDamaged;

};
ENGINE_END