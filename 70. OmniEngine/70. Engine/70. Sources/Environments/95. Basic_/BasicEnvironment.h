/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* OmniEngine */
#define OMNI_ENGINE VERITAS::OmniEngine
#define OMNI_ENGINE_BEGIN namespace OMNI_ENGINE {
#define OMNI_ENGINE_END }

/* Engine */
#define ENGINE OMNI_ENGINE::Engine
#define ENGINE_BEGIN namespace ENGINE {
#define ENGINE_END }
#define ENGINE_USING using ENGINE

/* External */
#define ENGINE_DX11
#define ENGINE_FMOD
#define ENGINE_IMGUI