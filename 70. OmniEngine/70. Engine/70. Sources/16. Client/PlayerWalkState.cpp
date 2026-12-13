#include "PlayerWalkState.h"

#include <90. Modules/50. Time_/70. Sources/20. System/System.h>

#include "FiniteStateMachine.h"

#include <25. Objects/30. Components_/Transform_/Transform.h>

#include <25. Objects/30. Components_/Animator_/Animator.h>

#include "25. Objects/30. Components_/Rigidbody_/Rigidbody.h"
#include <25. Objects/25. Actor_/GameObject.h>
#include <90. Modules/50. Input_/70. Sources/20. System/System.h>


#include <42. UIs/Logs_/CConsole.h>

ENGINE_BEGIN
bool PlayerWalkState::CanExecute()
{
	return SuperType::CanExecute() && (INPUT::System::Get(INPUT::KeyType::Right) == INPUT::InputState::Hold || INPUT::System::Get(INPUT::KeyType::Left) == INPUT::InputState::Hold);
}

void PlayerWalkState::Enter()
{
	SuperType::Enter();

	SMART_PTRS::WeakPtr<Animator> animator = _owner->GetGameObject()->GetComponent<Animator>();
	animator->SetAnimation(1);
}

void PlayerWalkState::Stop()
{
	SuperType::Stop();

	auto animator = _owner->GetGameObject()->GetComponent<Animator>();
	animator->SetAnimation(0);

	_isExit = true;
}

void PlayerWalkState::Update()
{
	SuperType::Update();

	int32 dir = INPUT::System::Get(INPUT::KeyType::Right) == INPUT::InputState::Hold ? 1 : -(INPUT::System::Get(INPUT::KeyType::Left) == INPUT::InputState::Hold);

	auto transform = _owner->GetGameObject()->GetComponent<Transform>();
	if (dir == 1)
	{
		transform->SetRotation({ 0, 180, 0 });
	}
	else if (dir == -1)
	{
		transform->SetRotation({ 0, 0, 0 });
	}

	auto rigidbody = _owner->GetGameObject()->GetComponent<Rigidbody>();
	rigidbody->SetVelocity({ dir * _speed, rigidbody->GetVelocity().y });

	if (INPUT::System::Get(INPUT::KeyType::Right) != INPUT::InputState::Hold && INPUT::System::Get(INPUT::KeyType::Left) != INPUT::InputState::Hold)
	{
		Stop();
	}
}
ENGINE_END