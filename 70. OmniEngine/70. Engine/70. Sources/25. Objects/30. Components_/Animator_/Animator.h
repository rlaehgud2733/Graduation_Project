#pragma once

#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/Animation_/Animation.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>


ENGINE_BEGIN
class Animation;
struct KeyFrame;

class Animator : public Component
{
	REFLECT_TYPE(Animator, Component)


public:
	virtual ~Animator() {}

public:
	void Load(const DataTree& current) override;

	void Save(tinyxml2::XMLElement* current) const override;

	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<Animator>();
	}

	void EngineUpdate() override;

	void Update() override;

	void DrawUpdate() const override;

	void SetAnimation(int32 index)
	{
		switch (index)
		{
		case 0:
			if (!_animation0.second)
				return;
			break;
		case 1:
			if (!_animation1.second)
				return;
			break;
		case 2:
			if (!_animation2.second)
				return;
			break;
		case 3:
			if (!_animation3.second)
				return;
			break;
		case 4:
			if (!_animation4.second)
				return;
			break;
		case 5:
			if (!_animation5.second)
				return;
			break;
		case 6:
			if (!_animation6.second)
				return;
			break;
		}
		_currentAnimationPair.first = index;
		_currentKeyframeIndex = 0;
		_sumTime = 0;
	}

	Keyframe GetCurrentKeyframe() const
	{
		if (!_currentAnimationPair.second)
			return Keyframe{};

		return _currentAnimationPair.second->GetKeyframes()[_currentKeyframeIndex];
	}

private:
	TUPLES::Pair<int32, SMART_PTRS::WeakPtr<Animation>> _currentAnimationPair;

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Animation>> _animation0;
	REFLECT_FIELD(_animation0)

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Animation>> _animation1;
	REFLECT_FIELD(_animation1)

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Animation>> _animation2;
	REFLECT_FIELD(_animation2)

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Animation>> _animation3;
	REFLECT_FIELD(_animation3)

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Animation>> _animation4;
	REFLECT_FIELD(_animation4)

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Animation>> _animation5;
	REFLECT_FIELD(_animation5)

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Animation>> _animation6;

	uint32 _currentKeyframeIndex;

	float _sumTime;

};
ENGINE_END
