#include "Player.h"

#include "PlayerIdleState.h"

#include "PlayerWalkState.h"

#include "PlayerJumpState.h"

#include "PlayerSkillFiniteStaet.h"

#include "PlayerAttackFiniteState.h"
#include "FiniteState.h"


ENGINE_BEGIN
void Player::Awake()
{
	_finiteStatePairs.push_back({ 1, SMART_PTRS::UniquePtr<PlayerIdleState>{ Val<OverloadTag> } });
	_finiteStatePairs[0].second->SetName("Idle");

	_finiteStatePairs.push_back({ 2, SMART_PTRS::UniquePtr<PlayerWalkState>{ Val<OverloadTag> } });
	_finiteStatePairs[1].second->SetName("Walk");

	_finiteStatePairs.push_back({ 3, SMART_PTRS::UniquePtr<PlayerJumpState>{ Val<OverloadTag> } });
	_finiteStatePairs[2].second->SetName("Jump");

	_finiteStatePairs.push_back({ 4, SMART_PTRS::UniquePtr<PlayerAttackFiniteState>{ Val<OverloadTag> } });
	_finiteStatePairs[3].second->SetName("Attack");

	_finiteStatePairs.push_back({ 4, SMART_PTRS::UniquePtr<PlayerSkillFiniteStaet>{ Val<OverloadTag> } });
	_finiteStatePairs[4].second->SetName("Skill");

	for (auto& finiteState : _finiteStatePairs)
	{
		finiteState.second->Init(SMART_PTRS::WeakPtr<FiniteStateMachine>{this});
	}

	_currentFiniteState.first = _finiteStatePairs[0].first;
	_currentFiniteState.second = _finiteStatePairs[0].second;
	_currentFiniteState.second->Enter();
}
ENGINE_END