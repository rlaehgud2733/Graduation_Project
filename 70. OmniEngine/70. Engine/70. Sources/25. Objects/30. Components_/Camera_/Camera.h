#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/25. Objects/30. Components_/Component.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Buffers_/Constants_/ConstantBuffer.h>

ENGINE_BEGIN
enum class ProjectionType
{
	Perspective,
	Orthographic,

	Count,
};

class ConstantBuffer;

class Camera : public Component
{
	using SuperType = Component;

public:
	Camera();
	~Camera();

public:
	STRINGS::Tag GetHash() const override
	{
		return REFLECTION::Name<Camera>();
	}

	void Awake() override;
	void Update() override;
	void LatedUpdate() override;

private:
	SMART_PTRS::UniquePtr<ConstantBuffer> cBuffer;

private:
	void ComputeToV();
	void ComputeToP();

public:
	const CameraConstant& GetCameraMatrixs() { return cMatrixs; }
	ProjectionType GetProjectionType() { return pType; }
	float GetFieldOfView() { return fieldOfView; }
	float GetNearZ() { return nearZ; }
	float GetFarZ() { return farZ; }

	void SetProjectionType(ProjectionType _pType);
	void SetFieldOfView(float _fieldOfView);
	void SetNearZ(float _nearZ);
	void SetFarZ(float _farZ);

private:
	CameraConstant cMatrixs;
	ProjectionType pType;
	float fieldOfView;
	float nearZ;
	float farZ;
};
ENGINE_END