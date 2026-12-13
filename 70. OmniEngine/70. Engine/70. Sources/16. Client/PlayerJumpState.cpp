#include "PlayerJumpState.h"

#include "FiniteStateMachine.h"

#include "25. Objects/30. Components_/Rigidbody_/Rigidbody.h"

#include <25. Objects/30. Components_/Colliders_/Collider.h>

#include <25. Objects/30. Components_/Animator_/Animator.h>


#include <42. UIs/Logs_/CConsole.h>

#include "25. Objects/30. Components_/Sounder_/Sounder.h"
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/25. Actor_/GameObject.h>
#include <90. Modules/50. Input_/70. Sources/20. System/System.h>

ENGINE_BEGIN
bool PlayerJumpState::CanExecute()
{
	return SuperType::CanExecute() && _owner->GetGameObject()->GetComponentAsUpCast<Collider>()->IsGround() && INPUT::System::Get(INPUT::KeyType::Alt) == INPUT::InputState::Down;
}

void PlayerJumpState::Enter()
{
	SuperType::Enter();

	_owner->GetGameObject()->GetComponent<Sounder>()->Play();

	_owner->GetGameObject()->GetComponent<Animator>()->SetAnimation(2);

	// _owner->GetGameObject()->GetComponent<RactangleCollider>()->SetGround(false);

	_owner->GetGameObject()->GetComponent<Rigidbody>()->AddForce(MATH::Vector2::UnitY * _force);
}

void PlayerJumpState::Stop()
{
	SuperType::Stop();

	_owner->GetGameObject()->GetComponent<Animator>()->SetAnimation(0);

	_state = JumpState::Ground;
}

void PlayerJumpState::Update()
{
	SuperType::Update();

	switch (_state)
	{
	case JumpState::Ground:
		_state = JumpState::Air;
		break;
	case JumpState::Air:
		if (_owner->GetGameObject()->GetComponent<Rigidbody>()->GetVelocity().y == 0.f)
		{
			_owner->GetGameObject()->GetComponent<Rigidbody>()->SetVelocity(MATH::Vector2::Zero);
			Stop();
		}
		break;
	}
}
ENGINE_END