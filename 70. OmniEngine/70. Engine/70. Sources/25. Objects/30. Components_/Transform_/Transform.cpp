#include "Transform.h"

ENGINE_BEGIN
void Transform::Load(const DataTree& current)
{
	_localPosition = current.Get<MATH::Vector3>("LocalPosition");

	_localRotation = current.Get<MATH::Vector3>("LocalRotation");

	_localScale = current.Get<MATH::Vector3>("LocalScale");

	UpdateMatrices();
}

void Transform::Save(tinyxml2::XMLElement* current) const
{
	auto* localPosElement = current->GetDocument()->NewElement("LocalPosition");
	localPosElement->SetAttribute("X", _localPosition.x);
	localPosElement->SetAttribute("Y", _localPosition.y);
	localPosElement->SetAttribute("Z", _localPosition.z);
	current->LinkEndChild(localPosElement);
	
	auto* localRotElement = current->GetDocument()->NewElement("LocalRotation");
	localRotElement->SetAttribute("X", _localRotation.x);
	localRotElement->SetAttribute("Y", _localRotation.y);
	localRotElement->SetAttribute("Z", _localRotation.z);
	current->LinkEndChild(localRotElement);
	
	auto* localScaleElement = current->GetDocument()->NewElement("LocalScale");
	localScaleElement->SetAttribute("X", _localScale.x);
	localScaleElement->SetAttribute("Y", _localScale.y);
	localScaleElement->SetAttribute("Z", _localScale.z);
	current->LinkEndChild(localScaleElement);
}

void Transform::UpdateMatrices()
{
	Quaternion rotQuat = ToQuaternion(_localRotation);

	_toParent = CreateTransfomation(_localScale, rotQuat, _localPosition);

	_toWorld = _parent ? _toParent * _parent->_toWorld : _toParent;

	_toWorld.Decompose(_scale, _rotation, _position);

	for (auto& child : _children)
	{
		child->UpdateMatrices();
	}
}


void Transform::EngineUpdate()
{
	SuperType::EngineUpdate();

	UpdateMatrices();
}

ENGINE_END