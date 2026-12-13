#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/90. Foundation_/70. Sources/20. Serialization/20. DataTree/50. _/DataTree.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Verification/_.h>

ENGINE_BEGIN
class EngineObject : public VERIFICATION::IVerify, public ISaveLoadable
{
	REFLECT_TOP(EngineObject)

public:
	virtual ~EngineObject() {}

	EngineObject() = default;

	EngineObject(const EngineObject&) = delete;

public:
	virtual void EngineUpdate() {}

	bool Verify() const override { return true; }

	void Load(const DataTree& current) override {}

	void Save(tinyxml2::XMLElement* current) const override {}

	virtual void Exit() {}

	const auto& GetName() const { return _name; }

	void SetName(const STRINGS::UTFString& name) { _name = name; }

	void SetName(STRINGS::UTFString&& name) { _name = move(name); }

private:
	STRINGS::UTFString _name;

};
ENGINE_END