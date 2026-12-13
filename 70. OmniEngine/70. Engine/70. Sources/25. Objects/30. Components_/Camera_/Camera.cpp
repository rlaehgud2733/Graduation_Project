#include "Camera.h"
#include <25. Objects/25. Actor_/GameObject.h>
#include <25. Objects/30. Components_/Transform_/Transform.h>
#include <90. Modules/60. Platform_/70. Sources/20. App/App.h>
#include <90. Modules/60. Platform_/70. Sources/60. Raws/50. Abstraction/Window.h>


ENGINE_BEGIN
Camera::Camera()
	: pType(ProjectionType::Perspective)
	, fieldOfView(45.f)
	, nearZ(1.f)
	, farZ(100.f)
{
	// cBuffer = make_shared<ConstantBuffer<SceneCameraConstant>>();
	// cBuffer->Set();
}
Camera::~Camera()
{
}

void Camera::Awake()
{
	// if (!GetTransform().lock())
	// 	GetGameObject().lock()->AddComponent<Transform>();

	ComputeToV();
	ComputeToP();
}
void Camera::Update()
{
	// if (GetTransform().lock()->IsChange())
	// 	ComputeToV();
}
void Camera::LatedUpdate()
{
	// cBuffer->Update(cMatrixs, Shader_Type::CVertexShader);
}

void Camera::ComputeToV()
{
	// cMatrixs._toV = GetTransform().lock()->GetToWorld().Invert();
	// cMatrixs._toVP = cMatrixs._toV * cMatrixs._toP;
}
void Camera::ComputeToP()
{
	if (pType == ProjectionType::Perspective)
	{
		cMatrixs._toP = DirectX::XMMatrixPerspectiveFovLH(MATH::ToRadian(fieldOfView), PLATFORM::App::Find("Main")->GetWidth() / (float)PLATFORM::App::Find("Main")->GetHeight(), nearZ, farZ);
	}
	else
	{
		cMatrixs._toP = DirectX::XMMatrixOrthographicLH(PLATFORM::App::Find("Main")->GetWidth(), PLATFORM::App::Find("Main")->GetHeight(), nearZ, farZ);
	}

	cMatrixs._toVP = cMatrixs._toV * cMatrixs._toP;
}

void Camera::SetProjectionType(ProjectionType _pType)
{
	pType = _pType;
	ComputeToP();
}
void Camera::SetFieldOfView(float _fieldOfView)
{
	fieldOfView = _fieldOfView;
	ComputeToP();
}
void Camera::SetNearZ(float _nearZ)
{
	nearZ = _nearZ;
	ComputeToP();
}
void Camera::SetFarZ(float _farZ)
{
	farZ = _farZ;
	ComputeToP();
}
ENGINE_END