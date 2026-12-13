#include "EnemyDeadFiniteState.h"
#include "Enemy.h"
#include <25. Objects/30. Components_/Animator_/Animator.h>
#include <25. Objects\20. Level_\20. Manager\SceneManager.h>
#include <30. Systems/Event_/EventManager.h>
#include <25. Objects/20. Level_/Scene.h>
#include "EnemySpawner.h"
#include "FiniteStateMachine.h"
#include <25. Objects/30. Components_/Sounder_/Sounder.h>
#include <45. Basics/Types.h>
#include <90. Modules/50. Time_/70. Sources/20. System/System.h>

ENGINE_BEGIN
bool EnemyDeadFiniteState::CanExecute()
{
	return SuperType::CanExecute() && SMART_PTRS::WeakPtrConvertor::Convert<Enemy>(_owner)->IsDamaged();
}

void EnemyDeadFiniteState::Enter()
{
	SuperType::Enter();

	_owner->GetGameObject()->GetComponent<Sounder>()->Play();
	auto animator = _owner->GetGameObject()->GetComponent<Animator>();
	animator->SetAnimation(1);

	_timer = 0.f;
	_isInvisible = false;
}

void EnemyDeadFiniteState::ForceStop()
{
	SuperType::ForceStop();

		auto animator = _owner->GetGameObject()->GetComponent<Animator>();
		animator->SetAnimation(0);
}

void EnemyDeadFiniteState::Update()
{
	SuperType::Update();


	if (_isInvisible)
		return;

	if (_timer >= 1.f)
	{
		SMART_PTRS::WeakPtr<GameObject> spawner = SceneManager::GetCurScene()->FindGameObjectByName("EnemySpawner");
		if (spawner)
		{
			spawner->GetComponent<EnemySpawner>()->ExcludeEnemy(SMART_PTRS::WeakPtrConvertor::Convert<Enemy>(_owner));
		}
		_isInvisible = true;
	}

	_timer += TIME::System::GetDelta();
}
ENGINE_END