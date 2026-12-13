#include "FiniteStateMachine.h"

#include "FiniteState.h"

#include <42. UIs/Logs_/CConsole.h>

ENGINE_BEGIN
FiniteStateMachine::FiniteStateMachine()
{
}

FiniteStateMachine::~FiniteStateMachine()
{
}

void FiniteStateMachine::Update()
{
	if (!_currentFiniteState.second)
		return;

	if (_currentFiniteState.second->_isExit)
	{
		for (int32 i = _finiteStatePairs.size() - 1; i >= 0; --i)
		{
			if (_finiteStatePairs[i].second->CanExecute())
			{
				_currentFiniteState.second->Stop();
				_currentFiniteState.first = _finiteStatePairs[i].first;
				_currentFiniteState.second = _finiteStatePairs[i].second;
				_currentFiniteState.second->Enter();
				break;
			}
		}
	}
	else
	{
		for (int32 i = _finiteStatePairs.size() - 1; i >= 0; --i)
		{
			if (_finiteStatePairs[i].first > _currentFiniteState.first && _finiteStatePairs[i].second->CanExecute())
			{
				_currentFiniteState.second->ForceStop();
				_currentFiniteState.first = _finiteStatePairs[i].first;
				_currentFiniteState.second = _finiteStatePairs[i].second;
				_currentFiniteState.second->Enter();
				break;
			}
		}
	}

	if (_currentFiniteState.second)
	{
		_currentFiniteState.second->Update();
	}
}

void FiniteStateMachine::ForceChange(int32 state)
{
	if (_currentFiniteState.second->_isExit)
	{
		_currentFiniteState.second->Stop();
		_currentFiniteState.first = _finiteStatePairs[state].first;
		_currentFiniteState.second = _finiteStatePairs[state].second;
		_currentFiniteState.second->Enter();
	}
	else
	{
		_currentFiniteState.second->ForceStop();
		_currentFiniteState.first = _finiteStatePairs[state].first;
		_currentFiniteState.second = _finiteStatePairs[state].second;
		_currentFiniteState.second->Enter();
	}
}
ENGINE_END