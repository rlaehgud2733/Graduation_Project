#include "PlayerIdleState.h"


ENGINE_BEGIN
bool PlayerIdleState::CanExecute()
{
	return SuperType::CanExecute();
}

void PlayerIdleState::ForceStop()
{
	SuperType::ForceStop();
}
ENGINE_END