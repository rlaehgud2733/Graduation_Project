#include "Sound.h"
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/50. _s/10. All/_.h>
#include <30. Systems/Sound_/SoundManager.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/20. Advenceds_/Variables.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/20. Advenceds_/Functions.h>

ENGINE_BEGIN
void Sound::Create(const STRINGS::UTFString& name, bool isLoop)
{

	if (isLoop)
	{
		SoundManager::GetSoundSystem()->createSound((SoundsPath + name).data(), FMOD_LOOP_NORMAL, 0, &_rawSound);
	}
	else
	{
		SoundManager::GetSoundSystem()->createSound((SoundsPath + name).data(), FMOD_LOOP_OFF, 0, &_rawSound);
	}
}
ENGINE_END