#pragma once

#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/EngineObject.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Array.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/LinkedList.h>
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN
class Component;

class MonoBehaviour;

template<typename T>
concept FromComponent = VERITAS::IsParent<T, ENGINE::Component>;

class GameObject : public EngineObject
{
private:
	using SuperType = EngineObject;

public:
	virtual void EngineUpdate() override;

	static SMART_PTRS::UniquePtr<GameObject> CreateGameObject();
	
	void Load(const DataTree& current) override;

	void Save(tinyxml2::XMLElement* current) const override;

	void Enter();

	void Update();

	void FixedUpdate();

	void Render();

	void Exit();

	template<typename T> requires FromComponent<T>
	SMART_PTRS::WeakPtr<T> GetComponentAsUpCast() const
	{
		for (auto& component : _assignedComponents)
		{
			if (dynamic_cast<T*>(const_cast<Component*>(component.second.Get())))
			{
				return SMART_PTRS::WeakPtrConvertor::Convert<T>(component.second);
			}
		}
        return {};
	}

	template<typename T> requires FromComponent<T>
	SMART_PTRS::WeakPtr<T> GetComponent() const
	{
		return SMART_PTRS::WeakPtrConvertor::Convert<T>(GetComponent(REFLECTION::Name<T>()));
	}

	template<typename T_Component> requires FromComponent<T_Component>
	SMART_PTRS::WeakPtr<T_Component> AddComponent()
	{
		return SMART_PTRS::WeakPtrConvertor::Convert<T_Component>(AddComponent(REFLECTION::Name<T_Component>()));
	}

	SMART_PTRS::WeakPtr<Component> GetComponent(STRINGS::Tag hash) const;

	SMART_PTRS::WeakPtr<Component> AddComponent(STRINGS::Tag hash);
	void DeleteComponent(STRINGS::Tag typeName);

	const auto& GetAssignedComponents() const { return _assignedComponents; }

	bool IsActive() { return _isActive; }

	void SetActive(bool active) { _isActive = active; }

private:
	DATA_STRUCTURES::Array<DATA_STRUCTURES::ArrayList<SMART_PTRS::UniquePtr<Component>>, static_cast<int32>(ComponentType::MonoBehavior)> _fixedComponentPairs;
	DATA_STRUCTURES::ArrayList<DATA_STRUCTURES::ArrayList<SMART_PTRS::UniquePtr<MonoBehaviour>>> _scriptedComponents;
	DATA_STRUCTURES::LinkedList<TUPLES::Pair<STRINGS::Tag, SMART_PTRS::WeakPtr<Component>>> _assignedComponents;
	bool _isActive = true;

};
ENGINE_END