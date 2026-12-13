#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Defines.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BlendState_/BlendState.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/SamplerState_/SamplerState.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/RasterizerState_/RasterizerState.h>
#include <90. Modules/70. Reflection_/70. Sources/12. All/All.h>

ENGINE_BEGIN
class RenderingSystem
{
	/* OTHERS */
	PLATFORM_CALLBACK_FRIEND;
	friend class Runner;


	/* CYCLES */
	/* Constructor */
	RenderingSystem() = delete;

	/* Initialize */
	static void initialize();

	/* Render */
	static void RenderBegin();
	static void RenderEnd();


	static void setResolution(int32 x, int32 y);

private:
	/* FIELDS */
	static inline D3D11_VIEWPORT _viewport;
	
	static inline SMART_PTRS::UniquePtr<class RasterizerState> _resterizerState;
	static inline SMART_PTRS::UniquePtr<class SamplerState> _samplerState;
	static inline SMART_PTRS::UniquePtr<class BlendState> _blendState;

	static inline Color _clear;
};
ENGINE_END