#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>

#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Audios_/Sound.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN

class Sound;

class Sounder : public Component
{
	REFLECT_TYPE(Sounder, Component)

public:
	~Sounder() override;

	void Load(const DataTree& current) override;

	void Save(tinyxml2::XMLElement* current) const override;

	STRINGS::Tag GetHash() const override { return REFLECTION::Name<Sounder>(); }

	void Play();

	void Exit() override;

	void Stop();

	void EngineUpdate() override;

private:
	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Sound>> _soundPair;
	REFLECT_FIELD(_soundPair)

	FMOD::Channel* _channel;

	int32 _play;
	REFLECT_FIELD(_play)
};
ENGINE_END