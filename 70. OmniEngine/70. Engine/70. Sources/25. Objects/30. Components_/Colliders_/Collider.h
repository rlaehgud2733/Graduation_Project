#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/10. All/_.h>

ENGINE_BEGIN
enum class ColliderType
{
	Circle,
	Ractangle,
};

class Collider : public Component
{
	REFLECT_TYPE(Collider, Component)

public:
	void Load(const DataTree& current) override;

	void Save(tinyxml2::XMLElement* current) const override;

	void Update() override;

	virtual void DebugRender() = 0;

	virtual ColliderType GetType() const = 0;

	void SetBoundCenter(const MATH::Vector2& pos);

	MATH::Vector2 GetBoundCenter() const;

	MATH::Vector2 GetPrevBoundCenter() const { return _prevBoundCenter; }

	const MATH::Vector2& GetCenter() const { return _center; }

	static bool IsCollision(SMART_PTRS::WeakPtr<class CircleCollider> circle, SMART_PTRS::WeakPtr<class RactangleCollider> ractangle);

	virtual bool IsCollision(SMART_PTRS::WeakPtr<Collider> other) = 0;

	virtual void OnCollisionEnter(SMART_PTRS::WeakPtr<Collider> other);

	virtual void OnCollisionStay(SMART_PTRS::WeakPtr<Collider> other);

	virtual void OnCollisionExit(SMART_PTRS::WeakPtr<Collider> other);

	int32 IsGround() const { return _isGround; }

	uint32 GetId() const { return _id; }

	void SetGround(bool isGround)
	{
		_isGround = isGround;
	}
	
private:
	int32 _isGround;

	MATH::Vector2 _center;

	MATH::Vector2 _prevBoundCenter;

	static uint32 _lastId;

	uint32 _id = _lastId++;


	REFLECT_FIELD(_isGround)
	REFLECT_FIELD(_center)
	REFLECT_FIELD(_prevBoundCenter)
};
ENGINE_END