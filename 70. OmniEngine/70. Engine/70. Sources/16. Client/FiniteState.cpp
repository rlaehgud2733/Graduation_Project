#include "FiniteState.h"

#include "FiniteStateMachine.h"


#include <42. UIs/Logs_/CConsole.h>

ENGINE_BEGIN
FiniteState::FiniteState()
{
}

FiniteState::~FiniteState()
{
}

void FiniteState::Update()
{

}

void FiniteState::Init(SMART_PTRS::WeakPtr<FiniteStateMachine> owner)
{
	_owner = owner;
}
ENGINE_END