/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Namespace */
#define REFLECTION VERITAS::Reflection
#define REFLECTION_BEGIN namespace REFLECTION {
#define REFLECTION_END }
#define REFLECTION_USING using namespace REFLECTION

/* API */
#ifdef REFLECTION_EXPORTS
#define REFLECTION_API __declspec(dllexport)
#else
#define REFLECTION_API __declspec(dllimport)
#endif