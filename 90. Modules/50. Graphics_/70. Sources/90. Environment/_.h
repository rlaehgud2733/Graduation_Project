/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Graphics */
#define VERITAS_DX11
#define VERITAS_DXGI

/* Namespace */
#define GRAPHICS VERITAS::Graphics
#define GRAPHICS_BEGIN namespace GRAPHICS {
#define GRAPHICS_END }
#define GRAPHICS_USING using namespace GRAPHICS

/* API */
#ifdef GRAPHICS_EXPORTS
#define GRAPHICS_API __declspec(dllexport)
#else
#define GRAPHICS_API __declspec(dllimport)
#endif