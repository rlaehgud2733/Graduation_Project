#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/EngineObject.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/25. Actor_/GameObject.h>
#include <70. OmniEngine/70. Engine/70. Sources/40. Transform/TransformData.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>

ENGINE_BEGIN
class GameObject;
class Scene : public EngineObject
{
	REFLECT_TYPE(Scene, EngineObject)

private:
	using SuperType = EngineObject;

public:
	void Enter();

	void Update();

	void FixedUpdate();

	void Render();

	void Exit();

public:
	void Save(tinyxml2::XMLElement* current) const override;

	void Load(const DataTree& current) override;

	SMART_PTRS::WeakPtr<GameObject> FindGameObjectByName(STRINGS::UTFString name)
	{
		for (const auto& gameObject : _gameObjects)
		{
			if (gameObject->GetName() == name)
			{
				return gameObject;
			}
		}
        return {};
	}

	const auto& GetGameObjects() const { return _gameObjects; }

	void RemoveGameObject(SMART_PTRS::WeakPtr<GameObject> gameObject)
	{
		for (int32 i = 0; i < _gameObjects.size(); ++i)
		{
			if (_gameObjects[i].Get() == gameObject.Get())
			{
				_gameObjects.erase(_gameObjects.begin() + i);
				break;
			}
		}
	}

	void AddGameObject(SMART_PTRS::UniquePtr<GameObject>&& gameObject)
	{
		if (gameObject)
		{
			_gameObjects.push_back(Move(gameObject));
		}
	}

	const auto& GetTransData() const { return _transData; }

	void SetTransData(const TransformData& transData) { _transData = transData; }

private:
	DATA_STRUCTURES::ArrayList<SMART_PTRS::UniquePtr<GameObject>> _gameObjects;

	TransformData _transData;

};
ENGINE_END