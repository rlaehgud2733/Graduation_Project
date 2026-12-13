#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>

ENGINE_BEGIN
class Inspector : public VERITAS::UI
{
private:
	using SuperType = UI;

	enum State
	{
		None,
		AddComponent,
	};

	enum class Source
	{
		Actor,
		Asset
	};
	
	Source _source = Source::Actor;

private:
	void FocusOff() override
	{
		SuperType::FocusOff();

		_state = State::None;
	}

	void Update() override;

	void Property(STRINGS::Tag name, void* instance) const;

private:
	State _state = State::None;

	int _prevHierarchyFrame = -1;
	int _prevAssetsFrame = -1;

};
ENGINE_END