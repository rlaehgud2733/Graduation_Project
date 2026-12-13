#pragma once

#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>

ENGINE_BEGIN
class Assets : public UI
{
public:
	enum class AssetKind { Scene, EngineResource, Texture };

	struct Asset
	{
		AssetKind kind = AssetKind::Scene;
		int32 type = 0;                  // EngineResourceType ¿Œµ¶Ω∫ (Scene¿∫ 0)
		STRINGS::UTFString name;

		bool Is(AssetKind k, int32 t, const STRINGS::UTFString& n) const { return kind == k && type == t && name == n; }
	};

	void Update() override;

	const Asset& GetSelected() const { return _selected; }

	void RenameSelected(const STRINGS::UTFString& newName);

	// public
	int GetSelectedFrame() const { return _selectedFrame; }
	void ClearSelected() { _selected = {}; }
	// private
	int _selectedFrame = -1;

private:
	template<typename T>
	void CreateResource(const char* prefix);

	template<typename TMap>
	void ListAssets(const char* label, AssetKind kind, int32 type, const TMap& assets);

	Asset _selected;
	Asset _pendingDelete;
	bool _hasPendingDelete = false;
};
ENGINE_END