#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/EngineObject.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/30. Systems/Rendering_/RenderingSystem.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>

ENGINE_BEGIN
enum class EngineResourceType
{
	Mesh,
	Shader,
	Material,
	Animation,
	Sound,

	Count,
};

class EngineResource : public EngineObject
{
	REFLECT_TYPE(EngineResource, EngineObject)

	using SuperType = EngineObject;


public:
	virtual ~EngineResource() {}
};
ENGINE_END