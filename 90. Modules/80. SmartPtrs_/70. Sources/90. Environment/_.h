/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Namespace */
#define SMART_PTRS VERITAS::SmartPtrs
#define SMART_PTRS_BEGIN namespace SMART_PTRS {
#define SMART_PTRS_END }
#define SMART_PTRS_USING using namespace SMART_PTRS

/* API */
#ifdef SMART_PTRS_EXPORTS
#define SMART_PTRS_API __declspec(dllexport)
#else
#define SMART_PTRS_API __declspec(dllimport)
#endif