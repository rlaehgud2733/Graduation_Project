/* Pragma*/
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* PRAGAMS */
// #pragma comment(lib, "90. Modules/80. SmartPtrs_/70. Outputs/" VERITAS_CONFIG_FOLDER_NAME "/SmartPtrManagement.lib")


/* INCLUDES */
#include <70. OmniEngine/70. Engine/80. Externals/Engines_/Resource.h>
#include <70. OmniEngine/70. Engine/70. Sources/Environments/95. Basic_/BasicEnvironment.h>


/* PRAGAMS */
#ifdef ENGINE_IMGUI
#pragma comment(lib, VERITAS_DIR "70. OmniEngine/70. Engine/80. Externals/Fmods_/fmod64.lib")
#endif


/* INCLUDES */
#ifdef VERITAS_WIN
#include <70. OmniEngine/70. Engine/70. Sources/Environments/90. Platforms_/OSs_/WinEnvironment.h>
#endif

#ifdef ENGINE_DX11
#include <70. OmniEngine/70. Engine/70. Sources/Environments/90. Platforms_/Graphics_/DirectX11Environment.h>
#endif

#ifdef ENGINE_FMOD
#include <70. OmniEngine/70. Engine/80. Externals/Fmods_/fmod.hpp>
#endif

/* TODO: 추후 AppSystem쪽으로 코드 넣기. */
#include <70. OmniEngine/70. Engine/80. Externals/Clients_/ClientCreate.h>