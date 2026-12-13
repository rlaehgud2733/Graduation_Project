#include "Sounder.h"

#include <30. Systems/Sound_/SoundManager.h>
#include <30. Systems/Resource_/ResourceManager.h>
#include <90. Modules/90. Foundation_/70. Sources/20. Serialization/20. DataTree/50. _/DataTree.h>

ENGINE_BEGIN
Sounder::~Sounder()
{
	Stop();
}

void Sounder::Load(const DataTree& current)
{
	_soundPair.first = current.Get<STRINGS::UTFString>("SoundName");
	_play = current.Get<int32>("Play");
}

void Sounder::Save(tinyxml2::XMLElement* current) const
{
	current->SetAttribute("SoundName", _soundPair.first.data());
	current->SetAttribute("Play", _play);
}

void Sounder::Play()
{
	SoundManager::GetSoundSystem()->playSound(_soundPair.second.Get()->Get(), 0, false, &_channel);
}

void Sounder::Exit()
{
	Stop();
}

void Sounder::Stop()
{
	_channel->stop();
}

void Sounder::EngineUpdate()
{
	const auto& sound = ResourceManager::Get<Sound>(_soundPair.first);
	if (_soundPair.second != sound)
		_soundPair.second = sound;

	bool isPlay = false;
	_channel->isPlaying(&isPlay);

	if (_play != -1)
	{
		if (_play)
		{
			if (!isPlay)
			{
				Play();
			}
		}
		else
		{
			if (isPlay)
			{
				Stop();
			}
		}
	}
}
ENGINE_END