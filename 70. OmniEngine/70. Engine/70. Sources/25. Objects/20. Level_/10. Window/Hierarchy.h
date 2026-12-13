#pragma once

#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/HashSet.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>

ENGINE_BEGIN
class Transform;

class Hierarchy : public UI
{
private:
	using Superype = UI;

	enum State
	{
		None,
		Popup,
	};

public:
	auto& GetLeftSelecteds() { return _leftSelecteds; }

	auto& GetRightSelected() { return _rightSelected; }

	int GetSelectedFrame() const { return _selectedFrame; }
	void ClearSelecteds()
	{
		_leftSelecteds.clear();
		_rightSelected = {};
	}
	int _selectedFrame = -1;

private:
	virtual void FocusOff() override
	{
		Superype::FocusOff();

		_state = State::None;
	}

	virtual void Update() override;

	void Arrange(const SMART_PTRS::WeakPtr<Transform>& transform);

private:
	DATA_STRUCTURES::HashSet<SMART_PTRS::WeakPtr<Transform>> _leftSelecteds;

	SMART_PTRS::WeakPtr<Transform> _rightSelected;

	State _state = State::None;

};
ENGINE_END