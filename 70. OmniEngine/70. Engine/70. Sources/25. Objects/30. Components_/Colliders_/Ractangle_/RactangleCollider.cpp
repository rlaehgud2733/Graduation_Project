#include "RactangleCollider.h"
#include <25. Objects/30. Components_/Colliders_/Circle_/CircleCollider.h>
#include <25. Objects/30. Components_/Rigidbody_/Rigidbody.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <25. Objects/35. Resources_/Mesh_/Mesh.h>
#include <25. Objects/35. Resources_/Material_/Material.h>

#include <30. Systems/Resource_/ResourceManager.h>
#include <25. Objects/25. Actor_/GameObject.h>

ENGINE_BEGIN
void RactangleCollider::Load(const DataTree& current)
{
	SuperType::Load(current);

	_isVisible = current.Get<int32>("Visible");
	
	_size = current.Get<MATH::Vector2>("Size");
}

void RactangleCollider::Save(tinyxml2::XMLElement* current) const
{
	SuperType::Save(current);

	current->SetAttribute("Visible", _isVisible);

	auto* size = current->GetDocument()->NewElement("Size");
	size->SetAttribute("X", _size.x);
	size->SetAttribute("Y", _size.y);
	current->LinkEndChild(size);
}

const MATH::Vector2& RactangleCollider::GetBoundSize()
{
	return _boundSize = MATH::Vector2{ GetGameObject()->GetComponent<Transform>()->GetScale().x, GetGameObject()->GetComponent<Transform>()->GetScale().y } *_size;
}

void RactangleCollider::DebugRender()
{
	if (_isVisible)
	{
		ResourceManager::Get<Mesh>("Quad")->Update();

		ResourceManager::Get<Material>("RactangleCollider")->Update();

		Matrix scale = CreateScale({ GetBoundSize().x, GetBoundSize().y, 0});

		Matrix pos = CreatePosition({ GetBoundCenter().x, GetBoundCenter().y, 0 });

		ResourceManager::Get<ConstantBuffer>("World")->Update(WorldConstant{ {}, scale * pos }, ShaderScopeType::Vertex);

		GRAPHICS::Context::Get()->DrawIndexed(ResourceManager::Get<Mesh>("Quad")->GetIndexBuffer()->GetCount(), 0, 0);
	}
}

void RactangleCollider::OnCollisionEnter(SMART_PTRS::WeakPtr<Collider> other)
{
	if (other->GetType() == ColliderType::Ractangle)
	{
		SMART_PTRS::WeakPtr<RactangleCollider> otherAsRactangle = SMART_PTRS::WeakPtrConvertor::Convert<RactangleCollider>(other);
		float ractangleTop = otherAsRactangle->GetBoundCenter().y + otherAsRactangle->GetBoundSize().y / 2.f;
		if (GetPrevBoundCenter().y - GetBoundSize().y / 2.f >= ractangleTop)
		{
			float right = GetPrevBoundCenter().x + GetBoundSize().x / 2.f;
			float left = GetPrevBoundCenter().x - GetBoundSize().x / 2.f;

			float ractangleRight = otherAsRactangle->GetBoundCenter().x + otherAsRactangle->GetBoundSize().x / 2.f;
			float ractangleLeft = otherAsRactangle->GetBoundCenter().x - otherAsRactangle->GetBoundSize().x / 2.f;

			if ((right >= ractangleLeft && right <= ractangleRight) || (left >= ractangleLeft && left <= ractangleRight))
			{
				// SetBoundCenter({ GetBoundCenter().x, ractangleTop + GetBoundSize().y / 2.f });

				// if (auto rigid = GetGameObject()->GetComponent<Rigidbody>())
				// {
				// 	rigid->SetVelocity({ rigid->GetVelocity().x, 0 });
				// }
				// 
				// SetGround(true);


				bool isGround = other->GetGameObject()->GetName().starts_with("Ground");

				if (isGround)
				{
					SetBoundCenter({ GetBoundCenter().x, ractangleTop + GetBoundSize().y / 2.f });
					if (auto rigid = GetGameObject()->GetComponent<Rigidbody>())
						rigid->SetVelocity({ rigid->GetVelocity().x, 0 });
					SetGround(true);
				}
			}
		}
	}
}

void RactangleCollider::OnCollisionExit(SMART_PTRS::WeakPtr<Collider> other)
{
	// SMART_PTRS::WeakPtr<RactangleCollider> otherAsRactangle = WeakSMART_PTRS::WeakPtrConvertor::Convert<RactangleCollider>(other);
    // 
	// float y1 = GetPrevBoundCenter().y;
	// float y2 = GetBoundSize().y;
	// float y3 = GetBoundSize().y / 2.f;
	// float y4 = GetPrevBoundCenter().y - GetBoundSize().y / 2.f;
    // 
	// float y5 = otherAsRactangle->GetBoundCenter().y;
	// float y6 = otherAsRactangle->GetBoundSize().y;
	// float y7 = otherAsRactangle->GetBoundSize().y / 2.f;
	// float y8 = otherAsRactangle->GetBoundCenter().y + otherAsRactangle->GetBoundSize().y / 2.f;
    // 
	// if (IsNear(GetPrevBoundCenter().y - GetBoundSize().y / 2.f, otherAsRactangle->GetPrevBoundCenter().y + otherAsRactangle->GetBoundSize().y / 2.f))
	// {
	// 	SetGround(false);
	// }

    SMART_PTRS::WeakPtr<RactangleCollider> otherAsRactangle =
        SMART_PTRS::WeakPtrConvertor::Convert<RactangleCollider>(other);

    if (!otherAsRactangle)
        return;

    const float bottom =
        GetPrevBoundCenter().y - GetBoundSize().y / 2.f;

    const float otherTop =
        otherAsRactangle->GetPrevBoundCenter().y
        + otherAsRactangle->GetBoundSize().y / 2.f;

    const float gap = bottom - otherTop;

	constexpr float kGroundEpsilon = 0.01f;
    if (gap >= -kGroundEpsilon)
    {
        SetGround(false);
    }
}

bool RactangleCollider::IsCollision(SMART_PTRS::WeakPtr<Collider> other)
{
	if (other->GetType() == ColliderType::Circle)
	{
		return SuperType::IsCollision(SMART_PTRS::WeakPtrConvertor::Convert<CircleCollider>(other), SMART_PTRS::WeakPtr<RactangleCollider>{ this });
	}
	else
	{
		return IsCollisionToRactangle(SMART_PTRS::WeakPtrConvertor::Convert<RactangleCollider>(other));
	}
}

bool RactangleCollider::IsCollisionToRactangle(SMART_PTRS::WeakPtr<RactangleCollider> other)
{
	const MATH::Vector2 otherSize = other->GetBoundSize();
	const MATH::Vector2 otherCenter = other->GetBoundCenter();
	const MATH::Vector2 myCenter = GetBoundCenter();
	const MATH::Vector2 mySize = GetBoundSize();

	if (((myCenter.x + (mySize.x / 2.f) < otherCenter.x - (otherSize.x / 2.f)) ||
		(myCenter.x - (mySize.x / 2.f) > otherCenter.x + (otherSize.x / 2.f)) ||
		(myCenter.y + (mySize.y / 2.f) < otherCenter.y - (otherSize.y / 2.f)) ||
		(myCenter.y - (mySize.y / 2.f) > otherCenter.y + (otherSize.y / 2.f))) !=
		(myCenter.x + GetBoundSize().x / 2.f < otherCenter.x - other->GetBoundSize().x / 2.f ||
			myCenter.x - GetBoundSize().x / 2.f > otherCenter.x + other->GetBoundSize().x / 2.f ||
			myCenter.y + GetBoundSize().y / 2.f < otherCenter.y - other->GetBoundSize().y / 2.f ||
			myCenter.y - GetBoundSize().y / 2.f > otherCenter.y + other->GetBoundSize().y / 2.f))
	{
		uint32 why = 100;
	}

	return 
	  !((GetBoundCenter().x + GetBoundSize().x / 2.f < other->GetBoundCenter().x - other->GetBoundSize().x / 2.f) ||
	    (GetBoundCenter().x - GetBoundSize().x / 2.f > other->GetBoundCenter().x + other->GetBoundSize().x / 2.f) ||
		(GetBoundCenter().y + GetBoundSize().y / 2.f < other->GetBoundCenter().y - other->GetBoundSize().y / 2.f) ||
		(GetBoundCenter().y - GetBoundSize().y / 2.f > other->GetBoundCenter().y + other->GetBoundSize().y / 2.f));
}
ENGINE_END