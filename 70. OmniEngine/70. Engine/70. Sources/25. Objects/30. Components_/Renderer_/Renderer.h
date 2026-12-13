#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>

#include <25. Objects/35. Resources_/Mesh_/Mesh.h>

#include <25. Objects/35. Resources_/Material_/Material.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

class Mesh;

class Material;

ENGINE_BEGIN
using DrawId = VERITAS::uint64;

class Renderer : public Component
{
private:
	REFLECT_TYPE(Renderer, Component)

	using SuperType = Component;

public:
	Renderer() = default;

	virtual ~Renderer() {}

public:
    STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<Renderer>();
	}

	void Load(const DataTree& current) override;

	void Save(tinyxml2::XMLElement* current) const override;

	void EngineUpdate() override;

	void Update() override;

	void Render();

	auto& GetMesh() { return _mesh; }

	void SetMeah(const SMART_PTRS::WeakPtr<Mesh>& mesh) { _mesh = mesh; }

	void SetMeah(SMART_PTRS::WeakPtr<Mesh>&& mesh) { _mesh = Move(mesh); }

	auto& GetMaterial() { return _material; }

	void SetMaterial(const SMART_PTRS::WeakPtr<Material>& material) { _material = material; }

	void SetMaterial(SMART_PTRS::WeakPtr<Material>&& material) { _material = Move(material); }

	DrawId GetDrawId();

protected:
	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Mesh>> _meshPair;
	REFLECT_FIELD(_meshPair)

	TUPLES::Pair<STRINGS::UTFString, SMART_PTRS::WeakPtr<Material>> _materialPair;
	REFLECT_FIELD(_materialPair)

	SMART_PTRS::WeakPtr<Mesh> _mesh;

	SMART_PTRS::WeakPtr<Material> _material;

	static DATA_STRUCTURES::HashMap<DrawId, DATA_STRUCTURES::ArrayList<SMART_PTRS::WeakPtr<class Transform>>> _draws;

};
ENGINE_END