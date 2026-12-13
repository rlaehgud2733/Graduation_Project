#pragma once

#include <90. Modules/90. Foundation_/70. Sources/50. Containers/10. All/_.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>

ENGINE_BEGIN
enum class HashType
{
	GraphicsResource,
	VertexSlot,
	IndexFormat,
	ConstantSlot,
	InstanceSlot,
	EngineResource,
	Component,

	Count,
};

class HashHelper
{
public:
	static const auto& GetStrings(HashType type)
	{
		// TODO => []
		return _hashStringMap.at(type);
	}

	static const auto& GetHashEnumMap(HashType type)
	{
		return _hashEnumMap.at(type);
	}

	static uint32 GetEnum(HashType type, STRINGS::Tag hash)
	{
		return _hashEnumMap.at(type).at(hash);
	}

private:
	static DATA_STRUCTURES::HashMap<HashType, DATA_STRUCTURES::ArrayList<STRINGS::Tag>> _hashStringMap;

	static DATA_STRUCTURES::HashMap<HashType, DATA_STRUCTURES::HashMap<STRINGS::Tag, uint32>> _hashEnumMap;

};
ENGINE_END