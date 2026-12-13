#include "StartSceneUI.h"
#include <25. Objects/20. Level_/20. Manager/SceneManager.h>

#include <25. Objects/20. Level_/Scene.h>

#include <25. Objects/25. Actor_/GameObject.h>

#include "25. Objects/30. Components_/Sounder_/Sounder.h"

ENGINE_BEGIN
void StartSceneUI::Update()
{
	// if (ImGui::Begin("StartSceneUI"))
	// {
	// 	if (ImGui::Button("LogIn", { 200, 50 }))
	// 	{
	// 		SceneManager::GetCurScene()->FindGameObjectByName("StartScene")->GetComponent<Sounder>()->Stop();
	// 		SceneManager::SetCurScene("PlayScene");
	// 	}
	// }
	// ImGui::End();
}
ENGINE_END