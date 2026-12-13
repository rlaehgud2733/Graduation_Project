#include "CircleCollider.h"

#include <25. Objects/30. Components_/Colliders_/Ractangle_/RactangleCollider.h>

ENGINE_BEGIN
bool CircleCollider::IsCollision(SMART_PTRS::WeakPtr<Collider> other)
{
	if (other->GetType() == ColliderType::Circle)
	{
		return IsCollisionToCircle(SMART_PTRS::WeakPtrConvertor::Convert<CircleCollider>(other));
	}
	else
	{
		return Super::IsCollision(SMART_PTRS::WeakPtr<CircleCollider>{this}, SMART_PTRS::WeakPtrConvertor::Convert<RactangleCollider>(other));
	}
}

bool CircleCollider::IsCollisionToCircle(SMART_PTRS::WeakPtr<CircleCollider> circle)
{
	return MATH::Vector2::DistanceSquared(GetCenter(), circle->GetCenter()) <= ::pow(GetRadius() + circle->GetRadius(), 2);
}

void CircleCollider::DebugRender()
{
}
ENGINE_END