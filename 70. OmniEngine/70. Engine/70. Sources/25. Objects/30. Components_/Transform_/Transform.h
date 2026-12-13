#pragma once
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>
#include <70. OmniEngine/70. Engine/70. Sources/44. Mathematics/Quaternion.h>
#include <70. OmniEngine/70. Engine/70. Sources/44. Mathematics/Matrix.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Math/10. All/_.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>

ENGINE_BEGIN
class Transform : public Component
{
private:
	REFLECT_TYPE(Transform, Component)
	using SuperType = Component;

public:
	void Load(const DataTree& current) override;

	void Save(tinyxml2::XMLElement* current) const override;

	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<Transform>();
	}

	auto& GetParent() const { return _parent; }

	auto& GetParent() { return _parent; }

	void SetParent(SMART_PTRS::WeakPtr<Transform>& parent)
	{
		if (_parent)
		{
            _parent->RemoveChild(SMART_PTRS::WeakPtr<Transform>{this});
		}

		_parent = parent;

        _parent->_children.push_back(SMART_PTRS::WeakPtr<Transform>{this});
	}

	void SetParent(SMART_PTRS::WeakPtr<Transform>&& parent)
	{
		if (_parent)
		{
			_parent->RemoveChild(SMART_PTRS::WeakPtr<Transform>{this});
		}

		_parent = Move(parent);


		_parent->_children.push_back(SMART_PTRS::WeakPtr<Transform>{this});
	}

	auto& GetChildren() const { return _children; }

	void AddChild(SMART_PTRS::WeakPtr<Transform>& child)
	{
		child->SetParent(SMART_PTRS::WeakPtr<Transform>{this});
	}

	void AddChild(SMART_PTRS::WeakPtr<Transform>&& child)
	{
		const auto& a = child.Get();
		child->SetParent(SMART_PTRS::WeakPtr<Transform>{this});
	}

	void RemoveChild(const SMART_PTRS::WeakPtr<Transform>& child)
	{
		_children.erase(find(_children.begin(), _children.end(), child));
	}

private:
	SMART_PTRS::WeakPtr<Transform> _parent;

	DATA_STRUCTURES::ArrayList<SMART_PTRS::WeakPtr<Transform>> _children;


private:
	void UpdateMatrices();


public:
	auto& GetPosition() const
	{
		return _position;
	}

	void SetPosition(const MATH::Vector3& position)
	{
		if (_parent)
		{
			SetLocalPosition(MATH::Vector3::Transform(position, _parent->_toWorld.Invert()));
		}
		else
		{
			SetLocalPosition(position);
		}
	}

	void SetPosition(MATH::Vector3&& position)
	{
		if (_parent)
		{
			SetLocalPosition(MATH::Vector3::Transform(Move(position), _parent->_toWorld.Invert()));
		}
		else
		{
			SetLocalPosition(Move(position));
		}
	}

	auto& GetRotation() const { return _rotation; }

	void SetRotation(const MATH::Vector3& rotation)
	{
		if (_parent)
		{
			SetLocalRotation(MATH::Vector3::TransformNormal(MATH::ToRadian(rotation), _parent->_toWorld.Invert()));
		}
		else
		{
			SetLocalRotation(rotation);
		}
	}

	void SetRotation(MATH::Vector3&& rotation)
	{
		if (_parent)
		{
			SetLocalRotation(MATH::Vector3::TransformNormal(MATH::ToRadian(rotation), _parent->_toWorld.Invert()));
		}
		else
		{
			SetLocalRotation(Move(rotation));
		}
	}

	auto& GetScale() const { return _scale; }

	auto& GetToWorld() const { return _toWorld; }

private:
	MATH::Vector3 _position = MATH::Vector3::Zero;

	Quaternion _rotation = Quaternion::Identity;

	MATH::Vector3 _scale = MATH::Vector3::One;

	Matrix _toWorld = Matrix::Identity;


public:
	auto& GetLocalPosition() const { return _localPosition; }

	void SetLocalPosition(const MATH::Vector3& localPosition)
	{
		_localPosition = localPosition;
		_isChanged = true;

		UpdateMatrices();
	}

	void SetLocalPosition(MATH::Vector3&& localPosition)
	{
		_localPosition = Move(localPosition);
		_isChanged = true;

		UpdateMatrices();
	}

	auto& GetLocalRotation() const { return _localRotation; }

	void SetLocalRotation(const MATH::Vector3& localRotation)
	{
		_localRotation = localRotation;
		_isChanged = true;

		UpdateMatrices();
	}

	void SetLocalRotation(MATH::Vector3&& localRotation)
	{
		_localRotation = Move(localRotation);
		_isChanged = true;

		UpdateMatrices();
	}

	auto& GetLocalScale() const { return _localScale; }

	void SetLocalScale(const MATH::Vector3& localScale)
	{
		_localScale = localScale;
		_isChanged = true;

		UpdateMatrices();
	}

	void SetLocalScale(MATH::Vector3&& localScale)
	{
		_localScale = Move(localScale);
		_isChanged = true;

		UpdateMatrices();
	}

	auto& GetToParent() const { return _toParent; }

	bool IsChanged() const { return _isChanged; }

private:
	MATH::Vector3 _localPosition = MATH::Vector3::Zero;
	REFLECT_FIELD(_localPosition)

	MATH::Vector3 _localRotation = MATH::Vector3::Zero;
	REFLECT_FIELD(_localRotation)

	MATH::Vector3 _localScale = MATH::Vector3::One;
	REFLECT_FIELD(_localScale)

	Matrix _toParent = Matrix::Identity;

	bool _isChanged = false;


private:
	virtual void EngineUpdate() override;
};
ENGINE_END