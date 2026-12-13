#pragma once

#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>

ENGINE_BEGIN
class Rigidbody : public Component
{
	REFLECT_TYPE(Rigidbody, Component)

public:
	STRINGS::Tag GetHash() const override { return REFLECTION::Name<Rigidbody>(); }

	void Update() override;

	const MATH::Vector2& GetVelocity() const { return _velocity; }

	void SetVelocity(const MATH::Vector2& velocity);

	void AddForce(const MATH::Vector2& force);

private:
	MATH::Vector2 _velocity;

	MATH::Vector2 _force;
	
	float _mass = 1.f;

	float _fricCoef = 1.f;

	float _gravCoef = 300.f;

};
ENGINE_END