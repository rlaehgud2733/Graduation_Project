#include "Hierarchy.h"
#include <25. Objects/20. Level_/20. Manager/SceneManager.h>
#include <30. Systems/Event_/EventManager.h>
#include <25. Objects/20. Level_/Scene.h>
#include <25. Objects/25. Actor_/GameObject.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>

ENGINE_BEGIN
void Hierarchy::Update()
{
	if (Begin("Hierarchy"))
	{
		for (const auto& gameObject : SceneManager::GetCurScene()->GetGameObjects())
		{
			const auto& transform = gameObject->GetComponent<Transform>();
			if (transform && !transform->GetParent())
				Arrange(transform);
		}

		if (VERITAS::UIManager::GetFocusd() == this)
		{
			if (_state == State::Popup)
			{
				ImGui::OpenPopup("HierarchyPopup");
				if (ImGui::BeginPopup("HierarchyPopup"))
				{
					if (_rightSelected.Get())   // ◀ 객체를 우클릭한 경우 → Delete만
					{
						if (ImGui::MenuItem("Delete"))
						{
							EventManager::Add({ EventType::DeleteGameObject, { (EventParam)_rightSelected.Get() } });
							_state = State::None;
							ClearSelecteds();
						}
					}
					else                        // 빈 곳을 우클릭한 경우 → Create만
					{
						if (ImGui::BeginMenu("Create"))
						{
							if (ImGui::MenuItem("GameObject"))
							{
								EventManager::Add({ EventType::CreateGameObject, { (EventParam)_rightSelected.Get() } });
								_state = State::None;
								ClearSelecteds();
							}
							ImGui::EndMenu();
						}
					}
					ImGui::EndPopup();
				}
		
				if (IsLeftClicked())
				{
					_state = State::None;
					ClearSelecteds();
				}
			}
			else if (IsRightClicked())
			{
				_state = State::Popup;
			}
		}
		else if (IsClicked())
		{
			VERITAS::UIManager::SetFocused(this);
		
			if (IsRightClicked())
			{
				_state = State::Popup;
			}
		}
	}
	End();
}

void Hierarchy::Arrange(const SMART_PTRS::WeakPtr<Transform>& transform)
{
	ImGuiTreeNodeFlags flag = ImGuiTreeNodeFlags_SpanFullWidth;
	
	if (transform->GetChildren().empty())
	{
		flag |= ImGuiTreeNodeFlags_Leaf;
	}
	else
	{
		flag |= ImGuiTreeNodeFlags_OpenOnArrow;
	}
	
	if (_leftSelecteds.find(transform) != _leftSelecteds.end())
	{
		flag |= ImGuiTreeNodeFlags_Selected;
	}
	
	if (ImGui::TreeNodeEx(transform->GetGameObject()->GetName().data(), flag))
	{
		if (ImGui::IsItemClicked(ImGuiMouseButton_Left))     // ◀ 추가
			_selectedFrame = ImGui::GetFrameCount();         // ◀ 추가

		if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
		{
			_leftSelecteds.clear();
			_rightSelected = transform;
		}
		else if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
		{
			if (ImGui::GetIO().KeyCtrl)
			{
				if (flag & ImGuiTreeNodeFlags_Selected)
				{
					_leftSelecteds.erase(transform);
				}
				else
				{
					_leftSelecteds.insert(transform);
				}
			}
			else
			{
				_leftSelecteds = { transform };
                _rightSelected = {};
			}
		}
		
		for (const auto& child : transform->GetChildren())
		{
			Arrange(child);
		}
	
		ImGui::TreePop();
	}
}
ENGINE_END