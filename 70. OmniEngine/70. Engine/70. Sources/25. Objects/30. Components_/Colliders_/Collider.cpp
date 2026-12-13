#include "Collider.h"
#include <25. Objects/30. Components_/Colliders_/Ractangle_/RactangleCollider.h>
#include <25. Objects/30. Components_/Colliders_/Circle_/CircleCollider.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/25. Actor_/GameObject.h>

ENGINE_BEGIN
void Collider::Load(const DataTree& current)
{
	_isGround = current.Get<int32>("IsGround");

	_center = current.Get<MATH::Vector2>("Center");

	_prevBoundCenter = GetBoundCenter();
}

void Collider::Save(tinyxml2::XMLElement* current) const
{
	current->SetAttribute("IsGround", _isGround);

	auto* center = current->GetDocument()->NewElement("Center");
	center->SetAttribute("X", _center.x);
	center->SetAttribute("Y", _center.y);
	current->LinkEndChild(center);
}

void Collider::Update()
{
	_prevBoundCenter = GetBoundCenter();
}

void Collider::SetBoundCenter(const MATH::Vector2& pos)
{
	GetGameObject()->GetComponent<Transform>()->SetPosition({ pos - _center });
}

MATH::Vector2 Collider::GetBoundCenter() const
{
	return GetGameObject()->GetComponent<Transform>()->GetPosition() + _center;
}

bool Collider::IsCollision(SMART_PTRS::WeakPtr<class CircleCollider> circle, SMART_PTRS::WeakPtr<class RactangleCollider> ractangle)
{
	const MATH::Vector2& distance = MATH::Abs(circle->GetCenter() - ractangle->GetCenter());
	const float radius = circle->GetRadius();
	const MATH::Vector2& size = ractangle->GetBoundSize();
	return !(distance.x > radius + size.x || distance.y > radius + size.y || distance.LengthSquared() > size.LengthSquared());
}

void Collider::OnCollisionEnter(SMART_PTRS::WeakPtr<Collider> other)
{
}

void Collider::OnCollisionStay(SMART_PTRS::WeakPtr<Collider> other)
{
}

void Collider::OnCollisionExit(SMART_PTRS::WeakPtr<Collider> other)
{
}

uint32 Collider::_lastId = 0;
ENGINE_END