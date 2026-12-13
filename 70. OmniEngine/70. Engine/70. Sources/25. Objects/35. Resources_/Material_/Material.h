#pragma once


#include "70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/EngineResource.h"

#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Buffers_/Constants_/ConstantBuffer.h>

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/30. Systems/Resource_/ResourceManager.h>


#include <25. Objects/35. Resources_/ShaderBundle_/ShaderBundle.h>


#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Texture_/Texture.h>


ENGINE_BEGIN
class Material : public EngineResource
{
private:
	REFLECT_TYPE(Material, EngineResource)

	using SuperType = EngineResource;
	

public:
	bool Verify() const override
	{
		return SuperType::Verify() && _shaderBundlePair.second->Verify() && _texturePair.second->Verify();
	}


public:
	friend class Renderer;

	void EngineUpdate() override
	{
		auto shader = ResourceManager::Get<C_ShaderBundle>(_shaderBundlePair.first);

		if (shader)
		{
			if (_shaderBundlePair.second != shader)
				_shaderBundlePair.second = shader;
		}

		auto texture = ResourceManager::Get<Texture>(_texturePair.first);

		if (texture)
		{
			if (_texturePair.second != texture)
				_texturePair.second = texture;
		}
	}

	void Update()
	{
		if (_shaderBundlePair.second)
		{
			_shaderBundlePair.second->Update();
		}

		if (_texturePair.second)
		{
			_texturePair.second->Update();
		}
	}


public:
	const auto& GetHishShader() const { return _shaderBundlePair.second; }
	void SetHighShader(STRINGS::UTFString name, const SMART_PTRS::WeakPtr<C_ShaderBundle>& highShader) { _shaderBundlePair.first = name; _shaderBundlePair.second = highShader; }
	void SetHighShader(STRINGS::UTFString name, SMART_PTRS::WeakPtr<C_ShaderBundle>&& highShader) { _shaderBundlePair.first = name; _shaderBundlePair.second = Move(highShader); }

	const auto& GetTexture() const { return _texturePair.second; }
	void SetTexture(STRINGS::UTFString name, const SMART_PTRS::WeakPtr<Texture>& texture) { _texturePair.first = name; _texturePair.second = texture; }
	void SetTexture(STRINGS::UTFString name, SMART_PTRS::WeakPtr<Texture>&& texture) { _texturePair.first = name; _texturePair.second = Move(texture); }

	bool DoInstancing() { return _doInstancing; }


	void Save(tinyxml2::XMLElement* current) const override
	{
		SuperType::Save(current);

		current->SetAttribute("Shader", _shaderBundlePair.first.data());
		current->SetAttribute("Texture", _texturePair.first.data());
		current->SetAttribute("DoInstancing", _doInstancing);
	}

	void Load(const DataTree& current) override
	{
		SuperType::Load(current);

		STRINGS::UTFString shaderName = current.Get<STRINGS::UTFString>("Shader");
		STRINGS::UTFString textureName = current.Get<STRINGS::UTFString>("Texture");

		SetHighShader(shaderName, ResourceManager::Get<C_ShaderBundle>(shaderName));
		SetTexture(textureName, ResourceManager::Get<Texture>(textureName));

		_doInstancing = current.Get<int32>("DoInstancing");   // ◀ DataTree가 bool을 지원하지 않으면 int로 저장/읽기
	}

private:
	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<C_ShaderBundle>> _shaderBundlePair;
	REFLECT_FIELD(_shaderBundlePair)

	// SMART_PTRS::WeakPtr<C_ShaderBundle> _highShader;

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Texture>> _texturePair;
	REFLECT_FIELD(_texturePair)

	// SMART_PTRS::WeakPtr<Texture> _texture;

	// S_ColorConstant _color = S_ColorConstant{ {}, {Color(1.f, 1.f, 1.f, 1.f)}};

	int32 _doInstancing = 0;
	REFLECT_FIELD(_doInstancing)

};
ENGINE_END