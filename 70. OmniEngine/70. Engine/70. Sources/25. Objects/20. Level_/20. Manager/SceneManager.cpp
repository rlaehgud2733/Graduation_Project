#include "SceneManager.h"
#include <45. Basics/20. Advenceds_/Variables.h>
#include <45. Basics/20. Advenceds_/Functions.h>

ENGINE_BEGIN
void SceneManager::Init()
{
	_sceneCamera->Init();

	if (DataTree::Load(ScenesPath + "SceneManagerData" + MetaDataExtension) /*document.LoadFile((ScenesPath + "SceneManagerData" + MetaDataExtension).data()) == tinyxml2::XMLError::XML_SUCCESS*/)
	{
		DataTree root = DataTree::GetRoot();
		STRINGS::UTFString curSceneName = root.Get<STRINGS::UTFString>("CurrentScene");

		// XmlElement* root = document.FirstChildElement();
		// String curSceneName = root->Attribute("CurrentScene");

		DataTree node = root.GetChild();
		//auto node = root.GetChild();
		
		for (; !node.IsEnd()/*node != nullptr*/; node = node.GetNext()/*NextSiblingElement()*/)
		{
			SMART_PTRS::UniquePtr<Scene> scene{ Val<OverloadTag> };
			scene->Load(node);
			_scenes[scene->GetName()] = Move(scene);
		}

		SetCurScene(Move(curSceneName));
	}
	else
	{
		AddScene("SampleScene");

		SetCurScene("SampleScene");
	}
}

void SceneManager::End()
{
	if (_isExitSave)
	{
		tinyxml2::XMLDocument document;

		// DataTree newRoot("SceneManager");
		// newRoot.Add("CurrentScene", _curScene->GetName());

		auto root = document.NewElement("SceneManager");
		root->SetAttribute("CurrentScene", _curScene->GetName().data());
		document.LinkEndChild(root);

		tinyxml2::XMLElement* node = nullptr;
		for (const auto& pair : _scenes)
		{
			// DataTree newNode(pair.first.data());
			// newRoot.LinkChild(newNode);

			node = document.NewElement(pair.first.data());
			pair.second->Save(node);
			root->LinkEndChild(node);
		}
		
		ASSERT(document.SaveFile((ScenesPath + "SceneManagerData" + MetaDataExtension).data()) == tinyxml2::XMLError::XML_SUCCESS);
	}
}

void SceneManager::AddScene(STRINGS::UTFString sceneName)
{
	SMART_PTRS::UniquePtr<Scene> scene{ Val<OverloadTag> };;

	scene->SetName(Move(sceneName));

	_scenes.emplace(scene->GetName(), Move(scene));
}

void SceneManager::SetCurScene(STRINGS::UTFString sceneName)
{
	if (_scenes.find(sceneName) == _scenes.end())
		return;

	if (_curScene)
	{
		_curScene->SetTransData(_sceneCamera->GetTransData());
		_curScene->Exit();
	}

	_curScene = _scenes[Move(sceneName)];

	auto t = _curScene->GetTransData();
	t.Pos.z = -540;
	_sceneCamera->SetTransData(t);
	_curScene->Enter();
}

void SceneManager::Save()
{
	tinyxml2::XMLDocument document;

	// DataTree newRoot("SceneManager");
	// newRoot.Add("CurrentScene", _curScene->GetName());

	auto root = document.NewElement("SceneManager");
	root->SetAttribute("CurrentScene", _curScene->GetName().data());
	document.LinkEndChild(root);

	tinyxml2::XMLElement* node = nullptr;
	for (const auto& pair : _scenes)
	{
		// DataTree newNode(pair.first.data());
		// newRoot.LinkChild(newNode);

		node = document.NewElement(pair.first.data());
		pair.second->Save(node);
		root->LinkEndChild(node);
	}

	ASSERT(document.SaveFile((ScenesPath + "SceneManagerData" + MetaDataExtension).data()) == tinyxml2::XMLError::XML_SUCCESS);
}

void SceneManager::DeleteScene(const STRINGS::UTFString& sceneName)
{
	auto it = _scenes.find(sceneName);
	if (it == _scenes.end())
		return;

	if (_curScene.Get() == it->second.Get())   // 실행 중인 씬은 삭제하지 않음
		return;

	_scenes.erase(it);
}

bool SceneManager::RenameScene(const STRINGS::UTFString& oldName, const STRINGS::UTFString& newName)
{
	auto it = _scenes.find(oldName);
	if (it == _scenes.end() || _scenes.find(newName) != _scenes.end())
		return false;

	auto scene = Move(it->second);
	_scenes.erase(it);
	_scenes[newName] = Move(scene);
	return true;
}


DATA_STRUCTURES::HashMap<STRINGS::UTFString, SMART_PTRS::UniquePtr<Scene>> SceneManager::_scenes;
SMART_PTRS::UniquePtr<SceneCamera> SceneManager::_sceneCamera{ Val<OverloadTag> };
SMART_PTRS::WeakPtr<Scene> SceneManager::_curScene;
bool SceneManager::_isExitSave = false;
ENGINE_END