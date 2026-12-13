#include "Scene.h"
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/25. Actor_/GameObject.h>
#include <25. Objects/30. Components_/Camera_/Camera.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <25. Objects/20. Level_/30. Camera/SceneCamera.h>
#include <25. Objects\20. Level_\20. Manager\SceneManager.h>

ENGINE_BEGIN
void Scene::Enter()
{
	for (auto& gameObject : _gameObjects)
	{
		gameObject->Enter();
	}
}

void Scene::Update()
{
	for (auto& gameObject : _gameObjects)
		gameObject->EngineUpdate();

	// TODO => DeadObject(이번 프레임에 삭제될 오브젝트) 순회 X
	for (auto& gameObject : _gameObjects)
		gameObject->Update();
}

void Scene::FixedUpdate()
{
	static float accedFixedTime = 0.f;

	// if ((accedFixedTime += DT) > FIXED_UPDATE_TIME)
	// {
	// 	uint32 count = accedFixedTime / FIXED_UPDATE_TIME;
	// 
	// 	while (count--)
	// 	{
	// 		// TODO => DeadObject(이번 프레임에 삭제될 오브젝트) 순회 X
	// 		for (const auto& go : _gameObjects)
	// 			go->FixedUpdate();
	// 	}
	// 
	// 	accedFixedTime = 0;
	// }
}

void Scene::Render()
{
	// TODO => DeadObject(이번 프레임에 삭제될 오브젝트) 순회 X
	for (auto& gameObject : _gameObjects)
		gameObject->Render();
}

void Scene::Exit()
{
	for (auto& gameObject : _gameObjects)
		gameObject->Exit();
}

void Scene::Load(const DataTree& current)
{
	SuperType::Load(current);

	SetName(current.Get<STRINGS::UTFString>("Name"));

	DataTree node = current.GetChild();
	for (; !node.IsEnd(); node = node.GetNext())
	{
		SMART_PTRS::UniquePtr<GameObject> gameObject{ Val<OverloadTag> };
		gameObject->Load(node);
		_gameObjects.push_back(Move(gameObject));
	}
}

void Scene::Save(tinyxml2::XMLElement* current) const
{
	SuperType::Save(current);

	current->SetAttribute("Name", GetName().data());

	tinyxml2::XMLElement* node = nullptr;
	for (const auto& gameObject : _gameObjects)
	{
		node = current->GetDocument()->NewElement(gameObject->GetName().data());
		gameObject->Save(node);
		current->LinkEndChild(node);
	}
}
ENGINE_END