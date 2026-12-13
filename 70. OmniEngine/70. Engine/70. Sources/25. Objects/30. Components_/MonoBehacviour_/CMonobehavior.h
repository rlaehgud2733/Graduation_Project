#pragma once

#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>

ENGINE_BEGIN
class MonoBehaviour : public Component
{
public:
	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<MonoBehaviour>();
	}
};
ENGINE_END