#include "Animator.h"
#include <30. Systems/Resource_/ResourceManager.h>

#include <35. Lows/Graphics_/20. Resources_/Buffers_/Constants_/ConstantBuffer.h>

#include <35. Lows/Graphics_/20. Resources_/Texture_/Texture.h>
#include <90. Modules/50. Time_/70. Sources/20. System/System.h>

ENGINE_BEGIN
void Animator::Load(const DataTree& current)
{
	_currentAnimationPair.first = current.Get<int32>("CurrentAnimation");
	_animation0.first = current.Get<STRINGS::UTFString>("Animation0");
	_animation1.first = current.Get<STRINGS::UTFString>("Animation1");
	_animation2.first = current.Get<STRINGS::UTFString>("Animation2");
	_animation3.first = current.Get<STRINGS::UTFString>("Animation3");
	_animation4.first = current.Get<STRINGS::UTFString>("Animation4");
	_animation5.first = current.Get<STRINGS::UTFString>("Animation5");
	_animation6.first = current.Get<STRINGS::UTFString>("Animation6");
}

void Animator::Save(tinyxml2::XMLElement* current) const
{
	current->SetAttribute("CurrentAnimation", _currentAnimationPair.first);
	current->SetAttribute("Animation0", _animation0.first.data());
	current->SetAttribute("Animation1", _animation1.first.data());
	current->SetAttribute("Animation2", _animation2.first.data());
	current->SetAttribute("Animation3", _animation3.first.data());
	current->SetAttribute("Animation4", _animation4.first.data());
	current->SetAttribute("Animation5", _animation5.first.data());
	current->SetAttribute("Animation6", _animation6.first.data());
}

void Animator::EngineUpdate()
{
	const auto& animation0 = ResourceManager::Get<Animation>(_animation0.first);
	if (_animation0.second != animation0)
		_animation0.second = animation0;

	const auto& animation1 = ResourceManager::Get<Animation>(_animation1.first);
	if (_animation1.second != animation1)
		_animation1.second = animation1;

	const auto& animation2 = ResourceManager::Get<Animation>(_animation2.first);
	if (_animation2.second != animation2)
		_animation2.second = animation2;

	const auto& animation3 = ResourceManager::Get<Animation>(_animation3.first);
	if (_animation3.second != animation3)
		_animation3.second = animation3;

	const auto& animation4 = ResourceManager::Get<Animation>(_animation4.first);
	if (_animation4.second != animation4)
		_animation4.second = animation4;

	const auto& animation5 = ResourceManager::Get<Animation>(_animation5.first);
	if (_animation5.second != animation5)
		_animation5.second = animation5;

	const auto& animation6 = ResourceManager::Get<Animation>(_animation6.first);
	if (_animation6.second != animation6)
		_animation6.second = animation6;

	switch (_currentAnimationPair.first)
	{
	case 0:
		if (_currentAnimationPair.second != _animation0.second)
		{
			_currentAnimationPair.second = _animation0.second;
			SetAnimation(0);
		}
		break;
	case 1:
		if (_currentAnimationPair.second != _animation1.second)
		{
			_currentAnimationPair.second = _animation1.second;
			SetAnimation(1);
		}
		break;
	case 2:
		if (_currentAnimationPair.second != _animation2.second)
		{
			_currentAnimationPair.second = _animation2.second;
			SetAnimation(2);
		}
		break;
	case 3:
		if (_currentAnimationPair.second != _animation3.second)
		{
			_currentAnimationPair.second = _animation3.second;
			SetAnimation(3);
		}
		break;
	case 4:
		if (_currentAnimationPair.second != _animation4.second)
		{
			_currentAnimationPair.second = _animation4.second;
			SetAnimation(4);
		}
		break;
	case 5:
		if (_currentAnimationPair.second != _animation5.second)
		{
			_currentAnimationPair.second = _animation5.second;
			SetAnimation(5);
		}
		break;
	case 6:
		if (_currentAnimationPair.second != _animation6.second)
		{
			_currentAnimationPair.second = _animation6.second;
			SetAnimation(6);
		}
		break;
	}
}

void Animator::Update()
{
	if (!_currentAnimationPair.second)
		return;
	
	const Keyframe& keyframe = _currentAnimationPair.second->_keyframes[_currentKeyframeIndex];
	
	_sumTime += TIME::System::GetDelta();
	if (_sumTime >= keyframe._duration)
	{
		++_currentKeyframeIndex;
	
		int32 totalCount = _currentAnimationPair.second->_keyframes.size();
		if (_currentKeyframeIndex >= totalCount)
		{
			if (_currentAnimationPair.second->_loop)
			{
				_currentKeyframeIndex = 0;
			}
			else
			{
				_currentKeyframeIndex = totalCount - 1;
			}
		}
	
		_sumTime = 0.f;
	}
}

void Animator::DrawUpdate() const
{
	if (!_currentAnimationPair.second)
		return;
	
	const Keyframe& keyframe = _currentAnimationPair.second->_keyframes[_currentKeyframeIndex];
	ResourceManager::Get<ConstantBuffer>("Animation2D")->Update(Animation2DConstant{ {}, keyframe._offset, keyframe._size, _currentAnimationPair.second->_texture->GetSize() }, ShaderScopeType::Vertex);
}
ENGINE_END