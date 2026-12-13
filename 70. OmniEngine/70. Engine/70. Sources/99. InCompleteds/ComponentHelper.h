#pragma once


#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Hash/_.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>


#define COMPONENT_HASH_CREATOR_PAIR(Type) REFLECTION::Name<Type>(), []() -> class Component* { return new Type; }


ENGINE_BEGIN
using ComponentCreator = class Component* (*)();
static class ComponentHelper
{
private:
	friend class EventManager;

	friend class GameObject;


private:
	ComponentHelper() {}
	~ComponentHelper() {}


private:
	template<typename T> requires FromMonoBehaviour<T>
	static void AddData()
	{
		AddCreator<T>();
	}


public:
	static const auto& GetCreator(STRINGS::Tag hashedComponent)
	{
		if (_creators.find(hashedComponent) != _creators.end())
		{
			return _creators[hashedComponent];
		}
		else
		{
			return _nullCreator;
		}
	}
	static const auto& GetCreators() { return _creators; }

private:
	template<typename T> requires FromMonoBehaviour<T>
	static void AddCreator()
	{
		_creators.emplace(COMPONENT_HASH_CREATOR_PAIR(T));
	}

private:
	static DATA_STRUCTURES::HashMap<STRINGS::Tag, ComponentCreator> _creators;
	static ComponentCreator _nullCreator;

};
ENGINE_END