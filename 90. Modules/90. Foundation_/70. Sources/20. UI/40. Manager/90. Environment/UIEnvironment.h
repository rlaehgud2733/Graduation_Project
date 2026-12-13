/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <Windows.h>
#include <d3d11.h>
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/95. Basics/Basics.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/10. All/_.h>


/* TYPES */
VERITAS_BEGIN
struct UIEnvironment
{
#ifdef VERITAS_IMGUI
    /* OS */
#ifdef VERITAS_WIN
    static inline HWND HWnd;
#endif

    /* Graphics */
    static inline ID3D11Device* Device;
    static inline ID3D11DeviceContext* Context;

    /* UI */
    static inline STRINGS::UTFString IniFileName;
    static inline DATA_STRUCTURES::ArrayList<SMART_PTRS::UniquePtr<UI>> UIs;
#endif
};
VERITAS_END