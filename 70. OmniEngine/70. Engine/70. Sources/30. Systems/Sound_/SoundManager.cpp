#include "SoundManager.h"

ENGINE_BEGIN
void SoundManager::Init()
{
	FMOD::System_Create(&_system);
	_system->init(32, FMOD_INIT_NORMAL, nullptr);
	// _system = system;
}

void SoundManager::End()
{
	_system->release();
	// _system.SetVoid(nullptr);
}

class FMOD::System* SoundManager::_system;
ENGINE_END