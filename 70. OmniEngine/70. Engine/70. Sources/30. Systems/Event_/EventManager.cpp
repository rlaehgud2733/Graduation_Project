#include "EventManager.h"

#include <25. Objects\20. Level_\20. Manager\SceneManager.h>
#include "25. Objects/20. Level_/Scene.h"
#include "25. Objects/25. Actor_/GameObject.h"
#include <25. Objects/30. Components_/Transform_/Transform.h>


ENGINE_BEGIN
void EventManager::Update()
{
	while (!_events.empty())
	{
		Event& event = _events.front();
	
		switch (event._type)
		{
		case EventType::CreateGameObject:
		{
			auto&& gameObject = GameObject::CreateGameObject();
			auto&& transform = gameObject->GetComponent<Transform>();
			if (Transform* parent = reinterpret_cast<Transform*>(event._params[0]))
				parent->AddChild(Move(transform));

			SceneManager::GetCurScene()->AddGameObject(Move(gameObject));
			break;
		}
		case EventType::DeleteGameObject:
		{
			auto* transform = reinterpret_cast<Transform*>(event._params[0]);
			if (transform)
				SceneManager::GetCurScene()->RemoveGameObject(transform->GetGameObject());
			break;
			break;
		}
		case EventType::Property:
		{
			// SERIALIZE_MGR->Add()
			break;
		}
		}
	
		_events.pop();
	}
}

void EventManager::Add(const Event& event)
{
	if (event._type == EventType::Count)
		return;

	_events.emplace(event);
}

void EventManager::Add(Event&& event)
{
	if (event._type == EventType::Count)
		return;

	_events.emplace(Move(event));
}

DATA_STRUCTURES::Queue<Event> EventManager::_events;
ENGINE_END