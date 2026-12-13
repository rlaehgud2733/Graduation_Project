#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>


ENGINE_BEGIN
class SoundManager
{
	/* OTHERS */
	friend class Runner;


	SoundManager() = delete;

private:
	static void Init();
	static void End();


public:
	static auto* GetSoundSystem() { return _system; }


private:
	static class FMOD::System* _system;
};
ENGINE_END