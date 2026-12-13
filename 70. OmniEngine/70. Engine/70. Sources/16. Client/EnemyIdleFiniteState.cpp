#include "EnemyIdleFiniteState.h"
#include <90. Modules/50. Time_/70. Sources/20. System/System.h>

ENGINE_BEGIN
void EnemyIdleFiniteState::Update()
{
	SuperType::Update();

	if (_timer >= 1.f)
	{
		Stop();
	}

	_timer += TIME::System::GetDelta();
}

void EnemyIdleFiniteState::Stop()
{
	SuperType::Stop();

	_timer = 0;
}
ENGINE_END