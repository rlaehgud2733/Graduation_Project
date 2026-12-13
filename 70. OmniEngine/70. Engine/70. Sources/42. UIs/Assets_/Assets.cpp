#include "Assets.h"
#include <string>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/20. Level_/20. Manager/SceneManager.h>
#include <70. OmniEngine/70. Engine/70. Sources/30. Systems/Resource_/ResourceManager.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/35. Resources_/Material_/Material.h>
// + Texture.h (경로는 프로젝트에 맞게)

ENGINE_BEGIN
namespace
{
	// 겹치지 않는 이름 생성 (NewScene0, NewScene1, ...)
	template<typename TExists>
	STRINGS::UTFString MakeUniqueName(const char* prefix, TExists exists)
	{
		for (int i = 0; ; ++i)
		{
			STRINGS::UTFString candidate{ (std::string(prefix) + std::to_string(i)).c_str() };
			if (!exists(candidate))
				return candidate;
		}
	}

	template<typename T>
	int32 TypeIndex() { return HashHelper::GetEnum(HashType::EngineResource, REFLECTION::Name<T>()); }

	template<typename T>   // 그래픽 리소스(Texture 등)용 인덱스
	int32 GraphicsTypeIndex() { return HashHelper::GetEnum(HashType::GraphicsResource, REFLECTION::Name<T>()); }
}

template<typename TMap>
void Assets::ListAssets(const char* label, AssetKind kind, int32 type, const TMap& assets)
{
	if (!ImGui::TreeNodeEx(label, ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_SpanFullWidth))
		return;

	for (const auto& asset : assets)
	{
		const STRINGS::UTFString& name = asset.first;

		ImGuiTreeNodeFlags flag = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_SpanFullWidth;
		if (_selected.Is(kind, type, name))
			flag |= ImGuiTreeNodeFlags_Selected;

		ImGui::TreeNodeEx(name.data(), flag);
		if (ImGui::IsItemClicked(ImGuiMouseButton_Right) ||
			ImGui::IsItemClicked(ImGuiMouseButton_Left))
		{
			_selected = { kind, type, name };
			_selectedFrame = ImGui::GetFrameCount();
		}

		// Scene 더블클릭 → 바로 그 씬으로 전환
		if (kind == AssetKind::Scene && ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))   // ◀ 추가
			SceneManager::SetCurScene(name);                                                                              // ◀ 추가

		// Texture는 파일에서 오는 것이라 Delete 메뉴를 띄우지 않음
		if (kind != AssetKind::Texture && ImGui::BeginPopupContextItem())
		{
			if (ImGui::MenuItem("Delete"))
			{
				_pendingDelete = { kind, type, name };
				_hasPendingDelete = true;
			}
			ImGui::EndPopup();
		}
	}

	ImGui::TreePop();
}

template<typename T>
void Assets::CreateResource(const char* prefix)
{
	int32 type = TypeIndex<T>();
	const auto& resources = ResourceManager::GetEngineResources()[type];

	STRINGS::UTFString name = MakeUniqueName(prefix, [&resources](const STRINGS::UTFString& n)
		{ return resources.find(n) != resources.end(); });

	ResourceManager::Assigned<T>(name, SMART_PTRS::UniquePtr<T>(new T()));
	_selected = { AssetKind::EngineResource, type, name };
	_selectedFrame = ImGui::GetFrameCount();
}

void Assets::Update()
{
	if (Begin("Assets"))
	{
		// Assets 창 위에서의 클릭만 처리
		bool hovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_RootAndChildWindows);
		if (hovered && (ImGui::IsMouseClicked(ImGuiMouseButton_Left) || ImGui::IsMouseClicked(ImGuiMouseButton_Right)))
		{
			VERITAS::UIManager::SetFocused(this);

			// 아이템이 아닌 빈 곳을 클릭했을 때만 선택 해제 + 팝업
			if (!ImGui::IsAnyItemHovered())
			{
				_selected = {};

				if (ImGui::IsMouseClicked(ImGuiMouseButton_Right))
					ImGui::OpenPopup("AssetsPopup");
			}
		}

		if (ImGui::BeginPopup("AssetsPopup"))
		{
			if (ImGui::BeginMenu("Create"))
			{
				if (ImGui::MenuItem("Scene"))
				{
					STRINGS::UTFString name = MakeUniqueName("NewScene", [](const STRINGS::UTFString& n)
						{ return SceneManager::GetScenes().find(n) != SceneManager::GetScenes().end(); });

					SceneManager::AddScene(name);
					_selected = { AssetKind::Scene, 0, name };
					_selectedFrame = ImGui::GetFrameCount();
				}
				else if (ImGui::MenuItem("Material"))
					CreateResource<Material>("NewMaterial");

				ImGui::EndMenu();
			}
			ImGui::EndPopup();
		}

		ListAssets("Scenes", AssetKind::Scene, 0, SceneManager::GetScenes());
		ListAssets("Materials", AssetKind::EngineResource, TypeIndex<Material>(), ResourceManager::GetEngineResources()[TypeIndex<Material>()]);
		ListAssets("Textures", AssetKind::Texture, GraphicsTypeIndex<Texture>(), ResourceManager::GetBaseResources()[GraphicsTypeIndex<Texture>()]);

		// 순회가 모두 끝난 뒤에 삭제 (순회 중 맵 변경 방지)
		if (_hasPendingDelete)
		{
			if (_pendingDelete.kind == AssetKind::Scene)
				SceneManager::DeleteScene(_pendingDelete.name);
			else if (_pendingDelete.kind == AssetKind::EngineResource)
				ResourceManager::DeleteEngineResource(_pendingDelete.type, _pendingDelete.name);

			if (_selected.Is(_pendingDelete.kind, _pendingDelete.type, _pendingDelete.name))
				_selected = {};

			_hasPendingDelete = false;
		}
	}
	End();
}

void Assets::RenameSelected(const STRINGS::UTFString& newName)
{
	if (_selected.kind == AssetKind::Texture)   // 텍스처는 파일 이름이 키라서 변경 불가
		return;

	if (_selected.name.empty() || newName.empty() || newName == _selected.name)
		return;

	bool ok = (_selected.kind == AssetKind::Scene)
		? SceneManager::RenameScene(_selected.name, newName)
		: ResourceManager::RenameEngineResource(_selected.type, _selected.name, newName);

	if (ok)
		_selected.name = newName;
}
ENGINE_END