#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/40. Transform/TransformData.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Buffers_/Constants_/ConstantBuffer.h>

ENGINE_BEGIN
class SceneCamera
{
private:
	friend class SceneManager;

public:
	static auto& GetSceneCamConstant() { return _constant; }

	static auto& GetTransData() { return _transData; }

	static void SetTransData(const TransformData& transData);

	static void SetProjection(
		float fOV,
		float nearZ,
		float farZ,
		float width,
		float height);

private:
	static void Init();

	static void Update();

private:
	static inline SMART_PTRS::WeakPtr<class ConstantBuffer> _buffer;

	static inline SceneCameraConstant _constant;

	static inline TransformData _transData;

	static inline bool _isChanged;

	static inline int32 _verticalSize = 1;


	static inline float _yaw = 0.f;
	static inline float _pitch = 0.f;

	static constexpr float _moveSpeed = 5.f;
	static constexpr float _rotSpeed = 0.2f;

};
ENGINE_END