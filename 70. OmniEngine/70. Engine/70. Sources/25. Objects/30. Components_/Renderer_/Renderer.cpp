#include "Renderer.h"
#include <25. Objects/25. Actor_/GameObject.h>
#include <25. Objects/35. Resources_/Mesh_/Mesh.h>
#include <25. Objects/35. Resources_/Material_/Material.h>
#include <30. Systems/Rendering_/RenderingSystem.h>
#include <30. Systems/Resource_/ResourceManager.h>
#include <25. Objects\20. Level_\20. Manager\SceneManager.h>
#include <35. Lows/Graphics_/20. Resources_/Geometry_/Geometry.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <35. Lows/Graphics_/20. Resources_/Buffers_/Index_/IndexBuffer.h>
#include "25. Objects/20. Level_/Scene.h"
#include <25. Objects/30. Components_/Camera_/Camera.h>
#include <25. Objects/20. Level_/30. Camera/SceneCamera.h>
#include "35. Lows/Graphics_/20. Resources_/Buffers_/Instancing_/InstancingBuffer.h"
#include "25. Objects/35. Resources_/ShaderBundle_/ShaderBundle.h"
#include <30. Systems/Rendering_/CFlowBufferManager.h>
#include <35. Lows/Graphics_/20. Resources_/Buffers_/Vertex_/VertexBuffer.h>
#include <35. Lows/Graphics_/20. Resources_/Shaders_/Vertex_/VertexShader.h>
#include <35. Lows/Graphics_/20. Resources_/Shaders_/Pixel_/PixelShader.h>
#include <35. Lows/Graphics_/20. Resources_/InputLayout_/InputLayout.h>
#include <25. Objects/30. Components_/Animator_/Animator.h>

ENGINE_BEGIN
DATA_STRUCTURES::HashMap<DrawId, DATA_STRUCTURES::ArrayList<SMART_PTRS::WeakPtr<Transform>>> Renderer::_draws;

void Renderer::Load(const DataTree& current)
{
	_meshPair.first = current.Get<STRINGS::UTFString>("MeshName");
	_materialPair.first = current.Get<STRINGS::UTFString>("MaterialName");
}

void Renderer::Save(tinyxml2::XMLElement* current) const
{
	current->SetAttribute("MeshName", _meshPair.first.data());
	current->SetAttribute("MaterialName", _materialPair.first.data());
}

void Renderer::EngineUpdate()
{
	auto mesh = ResourceManager::Get<Mesh>(_meshPair.first);

	if (_meshPair.second != mesh)
		_meshPair.second = mesh;

	auto material = ResourceManager::Get<Material>(_materialPair.first);

	if (_materialPair.second != material)
		_materialPair.second = material;

	if (material)
		material->EngineUpdate();
}

void Renderer::Update()
{
	SuperType::Update();

	// Instancing
	// DrawId id = GetDrawId();
	// if (id == INSTANCING_CANT)
	// 	return;
	// 
	// _draws[id].push_back(GetTransform());
}

void Renderer::Render()
{
	if (!_meshPair.second || !_materialPair.second)
		return;

	if (_meshPair.second->Verify() && _materialPair.second->Verify())
	{
		_meshPair.second->Update();

		_materialPair.second->Update();

		if (_materialPair.second->DoInstancing())
		{

		}
		else
		{
			MATH::Vector2 ratio;
			if (const auto& animator = GetGameObject()->GetComponent<Animator>())
			{
				animator->DrawUpdate();
				ratio = animator->GetCurrentKeyframe()._size;
			}
			else
			{
				ratio = _materialPair.second->GetTexture()->GetSize();
			}

			Matrix worldMat = Matrix::CreateScale(ratio.x, ratio.y, 1) * GetGameObject()->GetComponent<Transform>()->GetToWorld();

			ResourceManager::Get<ConstantBuffer>("World")->Update(WorldConstant{ {}, worldMat }, ShaderScopeType::Vertex);

			GRAPHICS::Context::Get()->DrawIndexed(_meshPair.second->GetIndexBuffer()->GetCount(), 0, 0);
		}
	}
}

DrawId Renderer::GetDrawId()
{
	return -1;
	// return Verify() ? mesh.lock()->GetId() * material.lock()->GetId() : INSTANCING_CANT;
}
ENGINE_END