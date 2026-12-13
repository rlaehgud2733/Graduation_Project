#pragma once

#include "70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/EngineResource.h"


ENGINE_BEGIN
class Sound : public EngineResource
{
	REFLECT_TYPE(Sound, EngineResource)

public:
	void Create(const STRINGS::UTFString& name, bool isLoop);

public:
	FMOD::Sound* Get() { return _rawSound; }

private:
	FMOD::Sound* _rawSound;

	int32 test;
	REFLECT_FIELD(test)
};
ENGINE_END