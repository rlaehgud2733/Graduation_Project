#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include "70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/EngineResource.h"
#include <99. InCompleteds/HashHelper.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Array.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/12. All/_.h>
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN
class Geometry;

template<typename T>
concept FromGraphicsResource = VERITAS::IsParent<T, ENGINE::BaseResource>;
template<typename T>
concept FromEngineResource = IsParent<T, EngineResource>;

class ResourceManager
{
	friend class Runner;
	template<typename T_Resource>
	using KeyResourcePairs = DATA_STRUCTURES::HashMap<STRINGS::UTFString, SMART_PTRS::UniquePtr<T_Resource>>;


	ResourceManager() = delete;

public:
	static void Init();
	static void CreateVertexBuffer(const STRINGS::UTFString& key, const SMART_PTRS::WeakPtr<Geometry>& geometry);
	static void CreateVertexBuffer(STRINGS::UTFString&& key, const SMART_PTRS::WeakPtr<Geometry>& geometry);
	static void CreateIndexBuffer(const STRINGS::UTFString& key, const SMART_PTRS::WeakPtr<Geometry>& geometry);
	static void CreateIndexBuffer(STRINGS::UTFString&& key, const SMART_PTRS::WeakPtr<Geometry>& geometry);
	static void CreateBasicFixedBuffers();
	static void CreateBasicFlowableBuffers();
	static void CreateBasicTexture();
	static void CreateBasicVertexShaders();
	static void CreateBasicPixelShaders();
	static void CreateBasicMesh();
	static void CreateBasicShader();
	static void CreateBasicMaterial();
	static void CreateBasicAnimation();
	static void CreateBasicSound();


	static const auto& GetBaseResources() { return _baseResources; }


	static void EngineUpdate();
	static void Save();               // Ctrl+S에서 호출
	static void LoadMaterials();      // Init에서 호출 (private에 둬도 됨)


public:
	template<typename T> requires FromGraphicsResource<T>
	static SMART_PTRS::WeakPtr<T> Get(const STRINGS::UTFString& key)
	{
		if (_baseResources[HashHelper::GetEnum(HashType::GraphicsResource, REFLECTION::Name<T>())].find(key) !=
			_baseResources[HashHelper::GetEnum(HashType::GraphicsResource, REFLECTION::Name<T>())].end())
		{
			return SMART_PTRS::WeakPtrConvertor::Convert<T>(_baseResources[HashHelper::GetEnum(HashType::GraphicsResource, REFLECTION::Name<T>())][key]);
		}
		else
		{
            return {};
		}
	}

	template<typename T> requires FromGraphicsResource<T>
	static void Assigned(STRINGS::UTFString key, SMART_PTRS::UniquePtr<T> resource)
	{
		if (_baseResources[HashHelper::GetEnum(HashType::GraphicsResource, REFLECTION::Name<T>())].find(key) ==
			_baseResources[HashHelper::GetEnum(HashType::GraphicsResource, REFLECTION::Name<T>())].end())
		{
			_baseResources[HashHelper::GetEnum(HashType::GraphicsResource, REFLECTION::Name<T>())][Move(key)] = Move(resource);
		}
	}

	template<typename T> requires FromEngineResource<T>
	static SMART_PTRS::WeakPtr<T> Get(const STRINGS::UTFString& key)
	{
		if (_engineResources[HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>())].find(key) !=
			_engineResources[HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>())].end())
		{
			return SMART_PTRS::WeakPtrConvertor::Convert<T>(_engineResources[HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>())][key]);
		}
		else
		{
            return {};
		}
	}

	template<typename T> requires FromEngineResource<T>
	static void Assigned(STRINGS::UTFString key, SMART_PTRS::UniquePtr<T> resource)
	{
		if (_engineResources[HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>())].find(key) ==
			_engineResources[HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>())].end())
		{
			_engineResources[HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>())][Move(key)] = Move(resource);
		}
	}


	static const auto& GetEngineResources() { return _engineResources; }

	static void DeleteEngineResource(int32 type, const STRINGS::UTFString& key) { _engineResources[type].erase(key); }

	static bool RenameEngineResource(int32 type, const STRINGS::UTFString& oldName, const STRINGS::UTFString& newName)
	{
		auto& map = _engineResources[type];

		auto it = map.find(oldName);
		if (it == map.end() || map.find(newName) != map.end())
			return false;

		auto resource = Move(it->second);
		map.erase(it);

		resource->SetName(newName);   // ◀ 추가: 객체가 가진 이름도 같이 갱신
		map[newName] = Move(resource);

		return true;
	}


private:
	static DATA_STRUCTURES::Array<KeyResourcePairs<BaseResource>, static_cast<int32>(BaseResourceType::Count)> _baseResources;
	static DATA_STRUCTURES::Array<KeyResourcePairs<EngineResource>, static_cast<int32>(EngineResourceType::Count)> _engineResources;
};
ENGINE_END