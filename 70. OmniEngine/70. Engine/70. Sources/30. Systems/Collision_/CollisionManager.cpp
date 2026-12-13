#include "CollisionManager.h"

#include <25. Objects\20. Level_\20. Manager\SceneManager.h>
#include <25. Objects/20. Level_/Scene.h>
#include "25. Objects/25. Actor_/GameObject.h"
#include <25. Objects/30. Components_/Colliders_/Collider.h>


ENGINE_BEGIN
void CollisionManager::Update()
{
	const auto& gameObjects = SceneManager::GetCurScene()->GetGameObjects();
	int32 size = gameObjects.size();
	for (int32 i = 0; i < size; ++i)
	{
		if (auto collider1 = gameObjects[i]->GetComponentAsUpCast<Collider>())
		{
			for (int32 j = i + 1; j < size; ++j)
			{
				if (auto collider2 = gameObjects[j]->GetComponentAsUpCast<Collider>())
				{
					if ((collider1->GetGameObject()->GetName() == "Enemy1" && collider2->GetGameObject()->GetName() == "Player") ||
						(collider2->GetGameObject()->GetName() == "Enemy1" && collider1->GetGameObject()->GetName() == "Player"))
					{
						int32 x = 100;
					}

					if (collider1->IsCollision(collider2))
					{
						if (_currentFrameCollisions.find(CollisionID(collider1->GetId(), collider2->GetId())._id) == _currentFrameCollisions.end())
						{
							_currentFrameCollisions[CollisionID(collider1->GetId(), collider2->GetId())._id] = true;

							collider1->OnCollisionEnter(collider2);

							collider2->OnCollisionEnter(collider1);
						}
						else
						{
							collider1->OnCollisionStay(collider2);

							collider2->OnCollisionStay(collider1);
						}
					}
					else
					{
						if ((collider1->GetGameObject()->GetName() == "Enemy1" && collider2->GetGameObject()->GetName() == "Player") ||
							(collider2->GetGameObject()->GetName() == "Enemy1" && collider1->GetGameObject()->GetName() == "Player"))
						{
							int32 x = 100;
						}

						if (_currentFrameCollisions.find(CollisionID(collider1->GetId(), collider2->GetId())._id) == _currentFrameCollisions.end())
							continue;

						_currentFrameCollisions.erase(CollisionID(collider1->GetId(), collider2->GetId())._id);

						collider1->OnCollisionExit(collider2);

						collider2->OnCollisionExit(collider1);
					}
				}
			}
		}
	}
}


DATA_STRUCTURES::HashMap<uint64, bool> CollisionManager::_currentFrameCollisions;
ENGINE_END