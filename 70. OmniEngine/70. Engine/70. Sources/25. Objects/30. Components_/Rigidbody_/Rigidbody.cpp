#include "Rigidbody.h"
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Transform_/Transform.h>
#include <90. Modules/50. Time_/70. Sources/20. System/System.h>

#include <25. Objects/30. Components_/Colliders_/Collider.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/25. Actor_/GameObject.h>

#define FRICTION 100

#define GRAVITY 10

ENGINE_BEGIN
void Rigidbody::Update()
{
	if (_force != MATH::Vector2::Zero)
	{
		_velocity += _force / _mass;
		_force = MATH::Vector2::Zero;
	}

	if (const auto& collider = GetGameObject()->GetComponentAsUpCast<Collider>())
	{
		if (collider->IsGround())
		{
			_velocity.x += abs(_velocity.x) > abs(_fricCoef * FRICTION * TIME::System::GetDelta())
				? -Sign(_velocity.x) * _fricCoef * FRICTION * TIME::System::GetDelta()
				: -_velocity.x;
		}
		else
		{
			_velocity.y -= _gravCoef * GRAVITY * TIME::System::GetDelta();
		}
	}

	GetGameObject()->GetComponent<Transform>()->SetPosition(_velocity * TIME::System::GetDelta() + GetGameObject()->GetComponent<Transform>()->GetPosition());
}

void Rigidbody::SetVelocity(const MATH::Vector2& velocity)
{
	_velocity = velocity;
}

void Rigidbody::AddForce(const MATH::Vector2& force)
{
	_force += force;
}
ENGINE_END