#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/EngineObject.h>

ENGINE_BEGIN
enum class ComponentType
{
	Transform,
	Camera,
	Renderer,
	Animator,
	Sounder,
	CircleCollider,
	RactangleCollider,
	Rigidbody,
	Player,
	PlayerAttackArea,
	Enemy,
	EnemySpawner,
	MonoBehavior,

	Count,
};

class Component : public EngineObject
{
private:
	REFLECT_TYPE(Component, EngineObject)

	friend class GameObject;


private:
	using SuperType = EngineObject;


public:
	Component() = default;

	virtual ~Component() {}


protected:
	virtual void Awake() {}

	virtual void Start() {}


protected:
	virtual void Update() {}

	virtual void LatedUpdate() {}

	virtual void FixedUpdate() {}

	virtual void DrawUpdate() const {}


protected:
	virtual void OnEnable() {}

	virtual void OnDisable() {}


public:
	const auto& GetGameObject() const
	{
		return _gameObject;
	}

	auto& GetGameObject()
	{
		return _gameObject;
	}

	virtual STRINGS::Tag GetHash() const = 0;

private:
	int32 TEST;
	REFLECT_FIELD(TEST);

	SMART_PTRS::WeakPtr<class GameObject> _gameObject;

};
ENGINE_END