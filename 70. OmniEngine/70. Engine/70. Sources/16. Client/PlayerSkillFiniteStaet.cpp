#include "PlayerSkillFiniteStaet.h"
#include <25. Objects\20. Level_\20. Manager\SceneManager.h>

#include "25. Objects/20. Level_/Scene.h"

#include "FiniteStateMachine.h"

#include "PlayerAttackArea.h"

#include <25. Objects/30. Components_/Transform_/Transform.h>

#include "25. Objects/30. Components_/Rigidbody_/Rigidbody.h"

#include <25. Objects/30. Components_/Animator_/Animator.h>

#include "25. Objects/30. Components_/Sounder_/Sounder.h"
#include <90. Modules/50. Time_/70. Sources/20. System/System.h>

ENGINE_BEGIN
bool PlayerSkillFiniteStaet::CanExecute()
{
	return SuperType::CanExecute() && INPUT::System::Get(INPUT::KeyType::Shift) == INPUT::InputState::Down;
}

void PlayerSkillFiniteStaet::Enter()
{
	SuperType::Enter();

	SMART_PTRS::WeakPtr<GameObject> area = SceneManager::GetCurScene()->FindGameObjectByName("PlayerSkillArea");
	area->GetComponent<PlayerAttackArea>()->SetAttacking(true);
	area->GetComponent<PlayerAttackArea>()->SetBoundCenter(MATH::Vector2{ _owner->GetGameObject()->GetComponent<Transform>()->GetPosition() });
	area->GetComponent<Sounder>()->Play();

	if (_owner->GetGameObject()->GetComponentAsUpCast<Collider>()->IsGround())
	{
		auto rigidbody = _owner->GetGameObject()->GetComponent<Rigidbody>();
		rigidbody->SetVelocity(MATH::Vector2::Zero);
	}


	_owner->GetGameObject()->GetComponent<Animator>()->SetAnimation(4);

	area->GetComponent<Animator>()->SetAnimation(0);

	_timer = 0;
}

void PlayerSkillFiniteStaet::Stop()
{
	SuperType::Stop();

	SMART_PTRS::WeakPtr<GameObject> area = SceneManager::GetCurScene()->FindGameObjectByName("PlayerSkillArea");
	if (area)
	{
		if (area->GetComponent<PlayerAttackArea>())
			area->GetComponent<PlayerAttackArea>()->SetAttacking(false);

		area->GetComponent<Transform>()->SetPosition(MATH::Vector3::Up * 2500);
	}

	if (_owner->GetGameObject()->GetComponent<Animator>())
		_owner->GetGameObject()->GetComponent<Animator>()->SetAnimation(0);
}

void PlayerSkillFiniteStaet::Update()
{
	SuperType::Update();
	
	if (_owner->GetGameObject()->GetComponent<Rigidbody>())
	{
		if (_owner->GetGameObject()->GetComponent<Rigidbody>()->GetVelocity().y == 0.f)
		{
			_owner->GetGameObject()->GetComponent<Rigidbody>()->SetVelocity(MATH::Vector2::Zero);
		}
	}

	if (_timer >= 0.75f)
	{
		Stop();
	}

	_timer += TIME::System::GetDelta();
}
ENGINE_END