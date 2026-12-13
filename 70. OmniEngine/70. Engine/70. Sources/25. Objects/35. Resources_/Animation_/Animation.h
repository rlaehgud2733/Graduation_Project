#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/EngineResource.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>


ENGINE_BEGIN
struct Keyframe
{
	MATH::Vector2 _offset{0.f, 0.f};

	MATH::Vector2 _size{0.f, 0.f};

	float _duration = 0.f;
};

class Animation : public EngineResource
{
private:
	friend class Animator;

	friend class ResourceManager;

public:
	~Animation() {}

public:
	void Update();

public:
	const auto& GetKeyframes() const { return _keyframes; }

private:
	SMART_PTRS::WeakPtr<class Texture> _texture;

	DATA_STRUCTURES::ArrayList<Keyframe>	_keyframes;

	bool _loop;

};
ENGINE_END