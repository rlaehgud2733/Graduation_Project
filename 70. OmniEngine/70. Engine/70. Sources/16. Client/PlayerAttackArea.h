#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Colliders_/Ractangle_/RactangleCollider.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>

ENGINE_BEGIN
class PlayerAttackArea : public RactangleCollider
{
	REFLECT_TYPE(PlayerAttackArea, RactangleCollider)

private:
	using SuperType = Collider;

public:
	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<PlayerAttackArea>();
	}

	void OnCollisionEnter(SMART_PTRS::WeakPtr<Collider> other) override;

	void SetAttacking(bool isAttacking) { _isAttacking = isAttacking; }

private:
	int32 _isAttacking = false;

};
ENGINE_END