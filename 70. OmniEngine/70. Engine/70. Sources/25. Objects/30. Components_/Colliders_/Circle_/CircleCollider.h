#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Colliders_/Collider.h>
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN
class CircleCollider : public Collider
{
	REFLECT_TYPE(CircleCollider, Collider)

private:
	using Super = Collider;

public:
	STRINGS::Tag GetHash() const
	{
		return REFLECTION::Name<CircleCollider>();
	}

	virtual ColliderType GetType() const override { return ColliderType::Circle; }

	virtual bool IsCollision(SMART_PTRS::WeakPtr<Collider> other) override;

	bool IsCollisionToCircle(SMART_PTRS::WeakPtr<CircleCollider> circle);

	float GetRadius() const { return _radius; }

private:
	float _radius;


	// Collider을(를) 통해 상속됨
	void DebugRender() override;

};
ENGINE_END