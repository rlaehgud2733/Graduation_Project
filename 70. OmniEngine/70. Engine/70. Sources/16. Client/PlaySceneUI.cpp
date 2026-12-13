#include "PlaySceneUI.h"

#include <25. Objects/20. Level_/20. Manager/SceneManager.h>

#include "25. Objects/20. Level_/Scene.h"

#include "25. Objects/25. Actor_/GameObject.h"

#include "25. Objects/30. Components_/Sounder_/Sounder.h"

ENGINE_BEGIN
void PlaySceneUI::Update()
{
	// if (ImGui::Begin("PlaySceneUI"))
	// {
	// 	if (ImGui::Button("LogOut", { 200, 50 }))
	// 	{
	// 		SceneManager::GetCurScene()->FindGameObjectByName("PlayScene")->GetComponent<Sounder>()->Stop();
	// 		SceneManager::SetCurScene("StartScene");
	// 	}
	// }
	// ImGui::End();
	// 
	// if (ImGui::Begin("Skill Key Setting"))
	// {
	// 	ImGui::Text("Move: Left, Right Arrow");
	// 	ImGui::Spacing();
	// 
	// 	ImGui::Text("Jump: Left Alt");
	// 	ImGui::Spacing();
	// 
	// 	ImGui::Text("Attack: Left Control");
	// 	ImGui::Spacing();
	// 	
	// 	ImGui::Text("Skill: Left Shift");
	// }
	// ImGui::End();
}
ENGINE_END