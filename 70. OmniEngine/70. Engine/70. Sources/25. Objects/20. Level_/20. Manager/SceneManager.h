#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include "70. OmniEngine/70. Engine/70. Sources/25. Objects/20. Level_/Scene.h"
#include "70. OmniEngine/70. Engine/70. Sources/25. Objects/20. Level_/30. Camera/SceneCamera.h"
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Sounder_/Sounder.h>
#include <90. Modules/50. Input_/70. Sources/20. System/System.h>

ENGINE_BEGIN
class SceneManager
{
	friend class Runner;


	SceneManager() = delete;

public:
	static void Init();

	static void End();

	static const auto& GetSceneCamera() { return _sceneCamera; }

	static const auto& GetScenes() { return _scenes; }

	static auto& GetCurScene() { return _curScene; }

	static void AddScene(STRINGS::UTFString sceneName);

	static void SetCurScene(STRINGS::UTFString sceneName);

	static void Save();

	static void DeleteScene(const STRINGS::UTFString& sceneName);
	static bool RenameScene(const STRINGS::UTFString& oldName, const STRINGS::UTFString& newName);

private:
	static void Update()
	{
		if (INPUT::System::Get(INPUT::KeyType::F1) == INPUT::InputState::Down)
		{
			SetCurScene("StartScene");
		}
		else if (INPUT::System::Get(INPUT::KeyType::F2) == INPUT::InputState::Down)
		{
			SetCurScene("PlayScene0");
		}
		else if (INPUT::System::Get(INPUT::KeyType::F3) == INPUT::InputState::Down)
		{
			SetCurScene("PlayScene1");
		}
		else if (INPUT::System::Get(INPUT::KeyType::F4) == INPUT::InputState::Down)
		{
			SetCurScene("PlayScene2");
		}
		else if (INPUT::System::Get(INPUT::KeyType::F5) == INPUT::InputState::Down)
		{
			SetCurScene("PlayScene3");
		}
		else if (INPUT::System::Get(INPUT::KeyType::F6) == INPUT::InputState::Down)
		{
			SetCurScene("PlayScene4");
		}

		_curScene->Update();

		_sceneCamera->Update();

		_curScene->Render();
	}


private:
	static DATA_STRUCTURES::HashMap<STRINGS::UTFString, SMART_PTRS::UniquePtr<Scene>> _scenes;

	static SMART_PTRS::UniquePtr<SceneCamera> _sceneCamera;

	static SMART_PTRS::WeakPtr<Scene> _curScene;

	static bool _isExitSave;
};
ENGINE_END