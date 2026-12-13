#include "EnemyWalkFiniteState.h"

#include "FiniteStateMachine.h"
#include <25. Objects/25. Actor_/GameObject.h>

#include <25. Objects/30. Components_/Animator_/Animator.h>

#include <25. Objects/30. Components_/Transform_/Transform.h>

#include <25. Objects/30. Components_/Rigidbody_/Rigidbody.h>

#include <90. Modules/50. Time_/70. Sources/20. System/System.h>

#include <42. UIs/Logs_/CConsole.h>

ENGINE_BEGIN
bool EnemyWalkFiniteState::CanExecute()
{
	return SuperType::CanExecute() && std::rand() % 4 <= 1;
}

void EnemyWalkFiniteState::Stop()
{
	SuperType::Stop();

	auto rigidbody = _owner->GetGameObject()->GetComponent<Rigidbody>();
	rigidbody->SetVelocity({ 0, rigidbody->GetVelocity().y });

	_timer = 0.f;
}

void EnemyWalkFiniteState::Update()
{
	SuperType::Update();

	auto trans = _owner->GetGameObject()->GetComponent<Transform>();
	if (trans->GetPosition().x >= 1090.f)
	{
		_dir = -1;
	}
	else if (trans->GetPosition().x <= -750.f)
	{
		_dir = 1;
	}
	else if (trans->GetPosition().y >= 100.f)
	{
		if (trans->GetPosition().x >= -800.f && trans->GetPosition().x <= 350)
		{
			if (trans->GetPosition().x >= 250.f)
			{
				_dir = -1;
			}
		}
		else if (trans->GetPosition().x >= 500 && trans->GetPosition().x <= 1100.f)
		{
			if (trans->GetPosition().x <= 590.f)
			{
				_dir = 1;
			}
		}
	}

	auto rigidbody = _owner->GetGameObject()->GetComponent<Rigidbody>();
	rigidbody->SetVelocity({ _dir * _speed, rigidbody->GetVelocity().y });

	if (_timer >= 3.f)
	{
		Stop();
	}

	_timer += TIME::System::GetDelta();
}
ENGINE_END