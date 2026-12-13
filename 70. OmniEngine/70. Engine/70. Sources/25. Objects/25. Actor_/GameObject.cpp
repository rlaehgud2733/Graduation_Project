#include "GameObject.h"
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>
#include <25. Objects/30. Components_/Renderer_/Renderer.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <25. Objects/30. Components_/Animator_/Animator.h>
#include <25. Objects/30. Components_/Camera_/Camera.h>
#include <25. Objects/30. Components_/MonoBehacviour_/CMonobehavior.h>
#include "25. Objects/20. Level_/Scene.h"
#include <25. Objects/20. Level_/20. Manager/SceneManager.h>
#include <99. InCompleteds/ComponentHelper.h>
#include "99. InCompleteds/HashHelper.h"

#include <25. Objects/30. Components_/Colliders_/Collider.h>

#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>

ENGINE_BEGIN
void GameObject::EngineUpdate()
{
	for (auto& sameTypeFixedComponents : _fixedComponentPairs)
	{
		for (auto& fixedComponent : sameTypeFixedComponents)
		{
			fixedComponent->EngineUpdate();
		}
	}
}

SMART_PTRS::UniquePtr<GameObject> GameObject::CreateGameObject()
{
	SMART_PTRS::UniquePtr<GameObject> gameObject{ Val<OverloadTag> };
	gameObject->SetName("GameObject");
	gameObject->AddComponent<Transform>();

	return gameObject;
}

void GameObject::Load(const DataTree& current)
{
    SuperType::Load(current);

    SetName(current.Get<STRINGS::UTFString>("Name"));

    auto componentNode = current.GetChild();

    for (; !componentNode.IsEnd();
        componentNode = componentNode.GetNext())
    {
		STRINGS::Tag componentName = UTFCharsView{ componentNode.GetName() };

        auto component = AddComponent(componentName);

        if (!component)
            continue;

        component->Load(componentNode);
    }
}

void GameObject::Save(tinyxml2::XMLElement* current) const
{
    SuperType::Save(current);

    current->SetAttribute("Name", GetName().data());

    for (const auto& fixedComponents : _fixedComponentPairs)
    {
        for (const auto& component : fixedComponents)
        {
            STRINGS::Tag componentName = component->GetHash();

            auto componentNode =
                current->GetDocument()->NewElement(componentName.GetView().data());

            component->Save(componentNode);
            current->LinkEndChild(componentNode);
        }
    }
}

void GameObject::Enter()
{
	for (auto& fixedComponents : _fixedComponentPairs)
	{
		for (auto& fixedComponent : fixedComponents)
		{
			fixedComponent->Awake();
		}
	}
}

void GameObject::Update()
{
	if (!_isActive)
		return;
	
	for (auto& sameTypeFixedComponents : _fixedComponentPairs)
	{
		for (auto& fixedComponent : sameTypeFixedComponents)
		{
			fixedComponent->Update();
		}
	}
}

void GameObject::FixedUpdate()
{
}

void GameObject::Render()
{
	if (!_isActive)
		return;
	
	if (SMART_PTRS::WeakPtr<Renderer> renderer = GetComponent<Renderer>())
		renderer->Render();

	if (SMART_PTRS::WeakPtr<Collider> collider = GetComponentAsUpCast<Collider>())
		collider->DebugRender();
}

void GameObject::Exit()
{
	for (auto& t : _assignedComponents)
	{
		t.second->Exit();
	}
}

SMART_PTRS::WeakPtr<Component> GameObject::GetComponent(STRINGS::Tag hash) const
{
	const auto& componentPair = find_if(_assignedComponents.begin(), _assignedComponents.end(), [&](const auto& pair) { return pair.first == hash; });
	if (componentPair != _assignedComponents.end())
	{
		return componentPair->second;
	}
	else
	{
        return {};
	}
}

SMART_PTRS::WeakPtr<Component> GameObject::AddComponent(STRINGS::Tag hash)
{
	ComponentType type = static_cast<ComponentType>(HashHelper::GetEnum(HashType::Component, hash));
	if (type == ComponentType::Count)
        return {};
	
	Component* cPtr = ComponentHelper::GetCreator(hash)();
	cPtr->_gameObject = SMART_PTRS::WeakPtr<GameObject>{ this };

    // if (SMART_PTRS::WeakPtrRegistry::IsExist(cPtr))
    // {
    //     int x = 100;
    // }
	
    SMART_PTRS::WeakPtr<Component> wComponent = {};
	
	if (type == ComponentType::MonoBehavior)
	{
		SMART_PTRS::UniquePtr<MonoBehaviour> script = SMART_PTRS::UniquePtr<MonoBehaviour>(static_cast<MonoBehaviour*>(cPtr));
		wComponent = script;
	
        if (!wComponent)
        {
            int x = 100;
        }

		_scriptedComponents[static_cast<uint16>(type)].emplace_back(Move(script));
	}
	else
	{
		SMART_PTRS::UniquePtr<Component> component = SMART_PTRS::UniquePtr<Component>(cPtr);
		wComponent = component;
	
        if (!wComponent)
        {
            int x = 100;
        }

		_fixedComponentPairs[static_cast<uint16>(type)].emplace_back(Move(component));
	}

	_assignedComponents.emplace_back(hash, wComponent);

	return wComponent;
}

void GameObject::DeleteComponent(STRINGS::Tag typeName)
{
	ComponentType type = static_cast<ComponentType>(HashHelper::GetEnum(HashType::Component, typeName));
	if (type == ComponentType::Count)
		return;

	for (auto it = _assignedComponents.begin(); it != _assignedComponents.end(); ++it)
	{
		if (!(it->first == typeName))
			continue;

		const Component* target = it->second.Get();
		_assignedComponents.erase(it);   // WeakPtr 항목을 먼저 제거 (이후 it는 사용 안 함)

		if (type == ComponentType::MonoBehavior)
		{
			auto& scripts = _scriptedComponents[static_cast<uint16>(type)];
			for (auto s = scripts.begin(); s != scripts.end(); ++s)
			{
				if (s->Get() == target)
				{
					scripts.erase(s);    // UniquePtr 제거 → Component 소멸자 호출
					break;
				}
			}
		}
		else
		{
			auto& components = _fixedComponentPairs[static_cast<uint16>(type)];
			for (auto c = components.begin(); c != components.end(); ++c)
			{
				if (c->Get() == target)
				{
					components.erase(c);
					break;
				}
			}
		}
		return;   // 같은 Tag가 여러 개여도 첫 번째만 삭제
	}
}
ENGINE_END