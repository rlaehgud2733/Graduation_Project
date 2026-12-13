#include "Animation.h"
// #include "pch.h"
// #include "Animation.h"

ENGINE_BEGIN
// Animation::Animation()
// 	: Super(ResourceType::ANIMATION)
// 	, texture{}
// 	, keyFrames{}
// 	, loop{} {
// }
// Animation::~Animation() {
// }
// 
// void Animation::load(const wstring& path) {
// 	tinyxml2::XMLDocument xmlDocument;
// 
// 	string pathStr(path.begin(), path.end());
// 	XMLError error = xmlDocument.LoadFile(pathStr.data());
// 	assert(error == XML_SUCCESS);
// 
// 	XMLElement* root = xmlDocument.FirstChildElement();
// 	string nameStr = root->Attribute("Name");
// 	name = wstring(nameStr.begin(), nameStr.end());
// 
// 	loop = root->BoolAttribute("Loop");
// 
// 	// Load Texture
// 
// 	XMLElement* node = root.GetChild();
// 	while (node) {
// 		KeyFrame keyFrame;
// 
// 		keyFrame.offset.x = node->FloatAttribute("OffsetX");
// 		keyFrame.offset.y = node->FloatAttribute("OffsetY");
// 		keyFrame.size.x = node->FloatAttribute("SizeX");
// 		keyFrame.size.y = node->FloatAttribute("SizeY");
// 		keyFrame.duration = node->FloatAttribute("Duration");
// 
// 		add_KeyFrame(keyFrame);
// 		node = node.GetNext();
// 	}
// }
// void Animation::save(const wstring& path) {
// 	tinyxml2::XMLDocument xmlDocument;
// 
// 	XMLElement* root = xmlDocument.NewElement("Animation");
// 	xmlDocument.LinkEndChild(root);
// 
// 	string nameStr(get_Name().begin(), get_Name().end());
// 	root->SetAttribute("Name", nameStr.data());
// 	root->SetAttribute("Loop", loop);
// 	root->SetAttribute("TexturePath", "TODO");
// 
// 	for (const KeyFrame& keyFrame : keyFrames) {
// 		XMLElement* node = xmlDocument.NewElement("KeyFrame");
// 		root->LinkEndChild(node);
// 
// 		node->SetAttribute("OffsetX", keyFrame.offset.x);
// 		node->SetAttribute("OffsetY", keyFrame.offset.y);
// 		node->SetAttribute("SizeX", keyFrame.size.x);
// 		node->SetAttribute("SizeY", keyFrame.size.y);
// 		node->SetAttribute("Duration", keyFrame.duration);
// 	}
// 
// 	string pathStr(path.begin(), path.end());
// 	XMLError error = xmlDocument.SaveFile(pathStr.data());
// 	assert(error == XML_SUCCESS);
// }

void Animation::Update()
{
}
ENGINE_END