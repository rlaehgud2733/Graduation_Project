/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Namespace */
#define PLATFORM VERITAS::Platform
#define PLATFORM_BEGIN namespace PLATFORM {
#define PLATFORM_END }
#define PLATFORM_USING using namespace PLATFORM

/* API */
#ifdef PLATFORM_EXPORTS
#define PLATFORM_API __declspec(dllexport)
#else
#define PLATFORM_API __declspec(dllimport)
#endif