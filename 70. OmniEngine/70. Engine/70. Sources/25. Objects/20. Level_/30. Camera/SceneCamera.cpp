#include "SceneCamera.h"
#include <30. Systems/Resource_/ResourceManager.h>
#include <35. Lows/Graphics_/20. Resources_/Buffers_/Constants_/ConstantBuffer.h>
#include <algorithm>
#include <DirectXMath.h>
#include <90. Modules/60. Platform_/70. Sources/20. App/App.h>
#include <90. Modules/50. Input_/70. Sources/20. System/System.h>

ENGINE_BEGIN
void SceneCamera::Init()
{
	_buffer = ResourceManager::Get<ConstantBuffer>("SceneCamera");

    SetProjection(
        90.f,
        0.001f,
        1000.f,
        PLATFORM::App::Find("Main")->GetWidth(),
		PLATFORM::App::Find("Main")->GetHeight()
	);
}

void SceneCamera::Update()
{
    static MATH::Vector2 mousePos;

    bool isUpdated = false;

    const auto rBtn = INPUT::System::Get(INPUT::KeyType::RButton);

    // 마우스 우클릭을 처음 누른 순간
    if (rBtn == INPUT::InputState::Down)
    {
        mousePos = INPUT::System::GetMousePos();
    }
    // 마우스 우클릭을 유지하는 동안
    else if (rBtn == INPUT::InputState::Hold)
    {
        const auto currentMousePos = INPUT::System::GetMousePos();

        const float deltaX = currentMousePos.x - mousePos.x;
        const float deltaY = currentMousePos.y - mousePos.y;

        mousePos = currentMousePos;

        // 마우스 이동량에 따른 회전
        const float sensitivity = MATH::ToRadian(_rotSpeed);

        _yaw += deltaX * sensitivity;
        _pitch += deltaY * sensitivity;

        // 상하 회전 제한 (약 -89도 ~ +89도)
        _pitch = std::clamp(
            _pitch,
            MATH::ToRadian(-89.f),
            MATH::ToRadian(89.f)
        );

        // Yaw / Pitch를 이용해 카메라 회전 생성
        _transData.Rot =
            Quaternion::CreateFromYawPitchRoll(
                _yaw,
                _pitch,
                0.f
            );

        isUpdated = true;

        // 이동 방향 계산
        MATH::Vector3 direction = MATH::Vector3::Zero;

        const auto forward = MATH::Vector3::Transform(
            MATH::Vector3(0.f, 0.f, 1.f),
            _transData.Rot
        );

        const auto right = MATH::Vector3::Transform(
            MATH::Vector3(1.f, 0.f, 0.f),
            _transData.Rot
        );

        // W / S : 바라보는 방향 기준 앞뒤
        if (INPUT::System::Get(INPUT::KeyType::W) == INPUT::InputState::Hold)
            direction += forward;

        if (INPUT::System::Get(INPUT::KeyType::S) == INPUT::InputState::Hold)
            direction -= forward;

        // A / D : 바라보는 방향 기준 좌우
        if (INPUT::System::Get(INPUT::KeyType::D) == INPUT::InputState::Hold)
            direction += right;

        if (INPUT::System::Get(INPUT::KeyType::A) == INPUT::InputState::Hold)
            direction -= right;

        // 대각선 이동 속도 보정
        if (direction.LengthSquared() > 0.f)
        {
            direction.Normalize();

            direction *= _moveSpeed /** TIME::System::GetDelta()*/;

            _transData.Pos += direction;

            isUpdated = true;
        }
    }

    if (isUpdated)
    {
        _transData.ToOut = CreateTransfomation(
            _transData.Sca,
            _transData.Rot,
            _transData.Pos
        );

        SetTransData(_transData);
    }

    if (_isChanged)
    {
        _buffer->Update(_constant, ShaderScopeType::Vertex);
        _isChanged = false;
    }
}

void SceneCamera::SetTransData(const TransformData& transData)
{
	_isChanged = true;

	_transData = transData;
    _transData.ToOut = CreateTransfomation(
        transData.Sca,
        transData.Rot,
        transData.Pos
    );

	_constant.SetToView(_transData.ToOut.Invert());
}

void SceneCamera::SetProjection(
    float fOV,
    float nearZ,
    float farZ,
    float width,
    float height)
{
    _isChanged = true;

    _constant.SetToProjection(
        DirectX::XMMatrixPerspectiveFovLH(
            DirectX::XMConvertToRadians(fOV),
            width / height,
            nearZ,
            farZ
        )
    );
}
ENGINE_END