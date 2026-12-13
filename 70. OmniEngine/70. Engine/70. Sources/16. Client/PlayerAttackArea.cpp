#include "PlayerAttackArea.h"

#include <16. Client/Enemy.h>

#include <25. Objects/20. Level_/20. Manager/SceneManager.h>

#include <25. Objects/20. Level_/Scene.h>

#include <25. Objects/30. Components_/Sounder_/Sounder.h>

ENGINE_BEGIN
void PlayerAttackArea::OnCollisionEnter(SMART_PTRS::WeakPtr<Collider> other)
{
	SuperType::OnCollisionEnter(other);

	if (_isAttacking && other->GetGameObject()->GetComponent<Enemy>())
	{
		SceneManager::GetCurScene()->FindGameObjectByName("HitSound")->GetComponent<Sounder>()->Play();

		other->GetGameObject()->GetComponent<Enemy>()->Damaged();
	}
}
ENGINE_END