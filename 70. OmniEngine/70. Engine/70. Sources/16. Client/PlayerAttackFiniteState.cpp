#include "PlayerAttackFiniteState.h"
#include <25. Objects/20. Level_/20. Manager/SceneManager.h>

#include "FiniteStateMachine.h"

#include <25. Objects/30. Components_/Animator_/Animator.h>

#include <25. Objects/30. Components_/Rigidbody_/Rigidbody.h>

#include <25. Objects/30. Components_/Colliders_/Collider.h>

#include "25. Objects/20. Level_/Scene.h"

#include "PlayerAttackArea.h"

#include <25. Objects/30. Components_/Transform_/Transform.h>

#include "25. Objects/30. Components_/Sounder_/Sounder.h"
#include <90. Modules/50. Time_/70. Sources/20. System/System.h>
#include <90. Modules/50. Input_/70. Sources/20. System/System.h>
ENGINE_BEGIN
bool PlayerAttackFiniteState::CanExecute()
{
	return SuperType::CanExecute() && INPUT::System::Get(INPUT::KeyType::Ctrl) == INPUT::InputState::Down;
}

void PlayerAttackFiniteState::Enter()
{
	SuperType::Enter();

	SMART_PTRS::WeakPtr<GameObject> area = SceneManager::GetCurScene()->FindGameObjectByName("PlayerAttackArea");

	area->GetComponent<Sounder>()->Play();
	area->GetComponent<PlayerAttackArea>()->SetAttacking(true);
	if (std::round(_owner->GetGameObject()->GetComponent<Transform>()->GetRotation().y) == 1.f)
	{
		area->GetComponent<PlayerAttackArea>()->SetBoundCenter(_owner->GetGameObject()->GetComponent<Transform>()->GetPosition() + _attackDist * MATH::Vector2::UnitX);
	}
	else
	{
		area->GetComponent<PlayerAttackArea>()->SetBoundCenter(_owner->GetGameObject()->GetComponent<Transform>()->GetPosition() + _attackDist * -MATH::Vector2::UnitX);
	}

	if (_owner->GetGameObject()->GetComponentAsUpCast<Collider>()->IsGround())
	{
		auto rigidbody = _owner->GetGameObject()->GetComponent<Rigidbody>();
		rigidbody->SetVelocity(MATH::Vector2::Zero);
	}

	_owner->GetGameObject()->GetComponent<Animator>()->SetAnimation(3);
	_timer = 0;
}

void PlayerAttackFiniteState::Stop()
{
	SuperType::Stop();

	SMART_PTRS::WeakPtr<GameObject> area = SceneManager::GetCurScene()->FindGameObjectByName("PlayerAttackArea");
	area->GetComponent<PlayerAttackArea>()->SetAttacking(false);
	area->GetComponent<Transform>()->SetPosition(MATH::Vector3::Up * 1500);

	_owner->GetGameObject()->GetComponent<Animator>()->SetAnimation(0);
}

void PlayerAttackFiniteState::Update()
{
	SuperType::Update();
	
	if (_owner->GetGameObject()->GetComponent<Rigidbody>()->GetVelocity().y == 0.f)
	{
		_owner->GetGameObject()->GetComponent<Rigidbody>()->SetVelocity(MATH::Vector2::Zero);
	}

	if (_timer >= 0.75f)
	{
		Stop();
	}

	_timer += TIME::System::GetDelta();
}
ENGINE_END