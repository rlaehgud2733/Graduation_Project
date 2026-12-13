#include "Enemy.h"

#include "EnemyIdleFiniteState.h"

#include "EnemyWalkFiniteState.h"

#include "EnemyDeadFiniteState.h"
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/25. Actor_/GameObject.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Renderer_/Renderer.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Animator_/Animator.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Sounder_/Sounder.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Colliders_/Ractangle_/RactangleCollider.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Rigidbody_/Rigidbody.h>

ENGINE_BEGIN
void Enemy::Awake()
{
	_finiteStatePairs.push_back({ 1, SMART_PTRS::UniquePtr<EnemyIdleFiniteState>{ Val<OverloadTag> } });
	_finiteStatePairs[0].second->SetName("Idle");
	
	_finiteStatePairs.push_back({ 1, SMART_PTRS::UniquePtr<EnemyWalkFiniteState>{ Val<OverloadTag> } });
	_finiteStatePairs[1].second->SetName("Walk");
	
	_finiteStatePairs.push_back({ 2, SMART_PTRS::UniquePtr<EnemyDeadFiniteState>{ Val<OverloadTag> } });
	_finiteStatePairs[2].second->SetName("Dead");

	
	for (auto& finiteState : _finiteStatePairs)
	{
		finiteState.second->Init(SMART_PTRS::WeakPtr<FiniteStateMachine>{this});
	}
	
	_currentFiniteState.first = _finiteStatePairs[1].first;
	_currentFiniteState.second = _finiteStatePairs[1].second;
	_currentFiniteState.second->Enter();
}

void Enemy::Damaged()
{
	_isDamaged = true;
}
ENGINE_END