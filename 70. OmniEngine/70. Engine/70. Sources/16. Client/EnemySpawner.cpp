#include "EnemySpawner.h"

#include <90. Modules/50. Time_/70. Sources/20. System/System.h>
#include <25. Objects\20. Level_\20. Manager\SceneManager.h>

#include <25. Objects/20. Level_/Scene.h>

#include "Enemy.h"

#include <25. Objects/25. Actor_/GameObject.h>

#include <25. Objects/30. Components_/Transform_/Transform.h>

ENGINE_BEGIN
void EnemySpawner::Awake()
{
	for (const auto& gameObject : SceneManager::GetCurScene()->GetGameObjects())
	{
		if (const auto& enemy = gameObject->GetComponent<Enemy>())
		{
			_enemys[enemy] = { gameObject->GetComponent<Transform>()->GetPosition(), 0.f };
			_enemys[enemy].second = -1.f;
		}
	}
}

void EnemySpawner::Update()
{
	for (auto& enemy : _enemys)
	{
		if (enemy.second.second > 0.f)
		{
			enemy.second.second += TIME::System::GetDelta();
	
			if (enemy.second.second >= _respawnTime)
			{
				enemy.second.second = -1.f;
				IncludeEnemy(enemy.first);
			}
		}
	}
}

void EnemySpawner::IncludeEnemy(SMART_PTRS::WeakPtr<Enemy> enemy)
{
	enemy->GetGameObject()->GetComponent<Transform>()->SetPosition(_enemys[enemy].first + MATH::Vector2::UnitY * 2);

	enemy->GetGameObject()->GetComponent<Enemy>()->SetDamaged(false);

	enemy->ForceChange(0);
}

void EnemySpawner::ExcludeEnemy(SMART_PTRS::WeakPtr<Enemy> enemy)
{
	auto t0 = enemy->GetGameObject().Get();
	auto t1 = enemy->GetGameObject()->GetComponent<Transform>();
	enemy->GetGameObject()->GetComponent<Transform>()->SetPosition({ 2500.f, 100.f, 0.f });
	_enemys[enemy].second = 0.001f;
}
ENGINE_END