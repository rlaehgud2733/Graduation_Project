#pragma once

#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>

ENGINE_BEGIN
class Enemy;

class EnemySpawner : public Component
{
public:
	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<EnemySpawner>();
	}

	void Awake() override;

	void Update() override;

	void IncludeEnemy(SMART_PTRS::WeakPtr<Enemy> enemy);

	void ExcludeEnemy(SMART_PTRS::WeakPtr<Enemy> enemy);

private:
	DATA_STRUCTURES::HashMap<SMART_PTRS::WeakPtr<Enemy>, TUPLES::Pair<MATH::Vector3, double>> _enemys;

	float _respawnTime = 5;

};
ENGINE_END