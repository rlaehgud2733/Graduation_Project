#pragma once
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Colliders_/Collider.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

ENGINE_BEGIN
class RactangleCollider : public Collider
{
	REFLECT_TYPE(RactangleCollider, Collider)

private:
	using SuperType = Collider;

public:
	void Load(const DataTree& current) override;

	void Save(tinyxml2::XMLElement* current) const override;

	STRINGS::Tag GetHash() const override { return REFLECTION::Name<RactangleCollider>(); }

	ColliderType GetType() const override { return ColliderType::Ractangle; }

	const MATH::Vector2& GetBoundSize();

	void DebugRender() override;

	void OnCollisionEnter(SMART_PTRS::WeakPtr<Collider> other) override;

	void OnCollisionExit(SMART_PTRS::WeakPtr<Collider> other) override;

	bool IsCollision(SMART_PTRS::WeakPtr<Collider> other) override;

	bool IsCollisionToRactangle(SMART_PTRS::WeakPtr<RactangleCollider> circle);

private:
	MATH::Vector2 _size;

	MATH::Vector2 _boundSize;

	int32 _isVisible;

	REFLECT_FIELD(_size)
	REFLECT_FIELD(_boundSize)
	REFLECT_FIELD(_isVisible)
};
ENGINE_END