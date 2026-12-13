#include "Inspector.h"
#include <algorithm>
#include <25. Objects/20. Level_/10. Window/Hierarchy.h>
#include <42. UIs/Assets_/Assets.h>
#include <25. Objects/20. Level_/20. Manager/SceneManager.h>
#include <25. Objects/25. Actor_/GameObject.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <25. Objects/35. Resources_/Material_/Material.h>
// + Texture.h (경로는 프로젝트에 맞게)
#include <99. InCompleteds/ComponentHelper.h>
#include "99. InCompleteds/HashHelper.h"
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/20. Advenceds_/Functions.h>
#include <30. Systems\UI_\ReflectionUI.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

ENGINE_BEGIN
enum class UIType
{
	Hierarchy,
	Inspector,
	Assets      // UIManager에 등록한 순서와 같아야 함
};

namespace
{
	template<typename T>
	int32 TypeIndex() { return HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>()); }
}

void Inspector::Update()
{
	if (Begin("Inspector"))
	{
		SMART_PTRS::WeakPtr<Hierarchy> hierarchy = SMART_PTRS::WeakPtrConvertor::Convert<Hierarchy>(VERITAS::UIManager::Get(static_cast<int32>(UIType::Hierarchy)));
		SMART_PTRS::WeakPtr<Assets> assets = SMART_PTRS::WeakPtrConvertor::Convert<Assets>(VERITAS::UIManager::Get(static_cast<int32>(UIType::Assets)));

		// 선택이 새로 일어난 쪽을 기준으로 상대편 선택 해제
		int hf = hierarchy->GetSelectedFrame();
		int af = assets->GetSelectedFrame();

		if (hf != _prevHierarchyFrame)      // Hierarchy에서 새로 선택됨 → 에셋 선택 해제
		{
			assets->ClearSelected();
			_prevHierarchyFrame = hf;
		}
		if (af != _prevAssetsFrame)         // Assets에서 새로 선택됨 → Actor 선택 해제
		{
			hierarchy->ClearSelecteds();
			_prevAssetsFrame = af;
		}

		bool showAsset = !assets->GetSelected().name.empty();

		const DATA_STRUCTURES::HashSet<SMART_PTRS::WeakPtr<Transform>>& leftSelecteds = hierarchy->GetLeftSelecteds();

		if (showAsset)
		{
			const auto& selected = assets->GetSelected();

			if (selected.kind == Assets::AssetKind::Texture)
			{
				ImGui::Text("%s", selected.name.data());   // Texture: 이름은 보기만 (파일 이름이 키)
			}
			else
			{
				static char nameBuf[256];
				static Assets::Asset shown;   // nameBuf가 채워진 대상

				if (!shown.Is(selected.kind, selected.type, selected.name))
				{
					strncpy_s(nameBuf, selected.name.data(), _TRUNCATE);
					shown = selected;
				}

				if (ImGui::InputText("##AssetName", nameBuf, sizeof(nameBuf), ImGuiInputTextFlags_EnterReturnsTrue))
				{
					assets->RenameSelected(STRINGS::UTFString{ nameBuf });
					shown = {};   // 성공·실패 모두 다음 프레임에 실제 이름으로 버퍼를 다시 채움
				}
			}
			ImGui::Separator();

			if (selected.kind == Assets::AssetKind::Scene)
			{
				const auto& scenes = SceneManager::GetScenes();
				auto it = scenes.find(selected.name);
				if (it != scenes.end())
					Property(REFLECTION::Name<Scene>(), const_cast<Scene*>(it->second.Get()));
			}
			else if (selected.kind == Assets::AssetKind::Texture)   // 크기 + 미리보기
			{
				auto tex = ResourceManager::Get<Texture>(selected.name);
				if (tex)
				{
					const auto& size = tex->GetSize();
					float texW = static_cast<float>(size.x);
					float texH = static_cast<float>(size.y);
					ImGui::Text("%.0f x %.0f", texW, texH);

					if (auto* srv = tex->GetSRV(); srv && texW > 0.f && texH > 0.f)
					{
						ImVec2 avail = ImGui::GetContentRegionAvail();    // 남은 가로·세로 영역

						float scaleX = avail.x / texW;
						float scaleY = avail.y / texH;
						float scale = (scaleX < scaleY) ? scaleX : scaleY;    // 더 빡빡한 쪽에 맞춤
						if (scale > 1.0f)
							scale = 1.0f;                                      // 원본보다 크게는 안 늘림

						if (scale > 0.f)
							ImGui::Image(reinterpret_cast<ImTextureID>(srv), ImVec2(texW * scale, texH * scale));
					}
				}
			}
			else if (selected.type == TypeIndex<Material>())
			{
				Property(REFLECTION::Name<Material>(), const_cast<Material*>(ResourceManager::Get<Material>(selected.name).Get()));
			}
		}
		else if (uint32 leftSelectedCnt = leftSelecteds.size(); leftSelectedCnt > 0)
		{
			if (leftSelectedCnt == 1)
			{
				SMART_PTRS::WeakPtr<GameObject> selectedGameObject = (*leftSelecteds.begin())->GetGameObject();

				// Actor 이름: 입력 후 Enter로 확정
				static char actorNameBuf[256];
				static const GameObject* shownActor = nullptr;      // 버퍼가 채워진 Actor
				static STRINGS::UTFString shownActorName;           // 버퍼를 채울 때의 이름

				const STRINGS::UTFString& curName = selectedGameObject->GetName();
				if (shownActor != selectedGameObject.Get() || !(shownActorName == curName))
				{
					strncpy_s(actorNameBuf, curName.data(), _TRUNCATE);
					shownActor = selectedGameObject.Get();
					shownActorName = curName;
				}

				if (ImGui::InputText("##GameObjectName", actorNameBuf, sizeof(actorNameBuf), ImGuiInputTextFlags_EnterReturnsTrue))
				{
					if (actorNameBuf[0] != '\0')
						const_cast<STRINGS::UTFString&>(curName) = STRINGS::UTFString{ actorNameBuf };
					shownActor = nullptr;   // 다음 프레임에 실제 이름으로 버퍼를 다시 채움
				}

				const STRINGS::Tag* deleteName = nullptr;

				for (const auto& assignedComponent : selectedGameObject->GetAssignedComponents())
				{
					bool open = ImGui::CollapsingHeader(assignedComponent.first.GetView().data());

					// 헤더 우클릭 시 Delete 팝업 (Transform은 제외)
					if (!(assignedComponent.first == REFLECTION::Name<Transform>()) && ImGui::BeginPopupContextItem())
					{
						if (ImGui::MenuItem("Delete"))
							deleteName = &assignedComponent.first;
						ImGui::EndPopup();
					}

					if (open)
					{
						Property(assignedComponent.first, const_cast<Component*>(assignedComponent.second.Get()));
					}
				}

				if (deleteName)   // 순회가 끝난 뒤 삭제
				{
					STRINGS::Tag name = *deleteName;
					selectedGameObject->DeleteComponent(name);
				}
			}
			else
			{
				// TODO => Show overlapping components
			}

			if (ImGui::Button("AddComponent"))
				_state ^= State::AddComponent;

			if (_state & State::AddComponent)
			{
				static STRINGS::UTFString inputtedName;
				REFLECTION::InputStr("##inputedName", &inputtedName);
				if (!inputtedName.empty())
				{
					for (const auto& componentName : HashHelper::GetStrings(HashType::Component))
					{
						if (STRINGS::ToLower(STRINGS::UTFString{ componentName.GetView() }).find(STRINGS::ToLower(inputtedName)) != STRINGS::WideString::npos)
						{
							if (ImGui::BeginListBox("##ComponentList"))
							{
								if (ImGui::Selectable(componentName.GetView().data()))
								{
									for (SMART_PTRS::WeakPtr<Transform> leftSelected : leftSelecteds)
										leftSelected->GetGameObject()->AddComponent(componentName);
									_state &= ~State::AddComponent;
								}
								ImGui::EndListBox();
							}
						}
					}
				}
			}
		}
	}
	End();
}

void Inspector::Property(STRINGS::Tag name, void* instance) const
{
	using namespace Reflection;

	if (instance == nullptr)
	{
		ImGui::Text("Null");
		return;
	}

	auto type = Manager::Get(name);

	if (!type)   // 리플렉션에 등록되지 않은 타입이면 건너뜀 (null 역참조 방지)
	{
		ImGui::TextDisabled("%s (not reflected)", name.GetView().data());
		return;
	}

	if (type->GetParent())
	{
		Property(type->GetParent()->GetName(), instance);
	}

	for (const auto& reflectionPair : type.Get()->GetFields())
	{
		auto* field = reflectionPair.second.Get();
		void* address = field->GetAddress(instance);

		auto t = field->GetTypeName();
		const auto& inputFunc = InputFuncs.find(field->GetTypeName());

		if (inputFunc != InputFuncs.end())
		{
			inputFunc->second(
				reflectionPair.first,
				address
			);

			continue;
		}

		if (!ImGui::TreeNode(reflectionPair.first.GetView().data()))
		{
			continue;
		}


		auto pointer = field->IsPtr();

		if (!pointer)
		{
			Property(
				field->GetTypeName(),
				address
			);
		}
		else if (pointer._Depth == 1)
		{
			// address == T**
			auto* pointed = *static_cast<void**>(address);

			if (pointed != nullptr)
			{
				Property(
					pointer._PointeeName,
					pointed
				);
			}
			else
			{
				ImGui::Text("Null");
			}
		}

		ImGui::TreePop();
	}
}
ENGINE_END