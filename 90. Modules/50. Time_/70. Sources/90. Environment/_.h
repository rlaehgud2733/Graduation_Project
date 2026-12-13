/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Namespace */
#define TIME VERITAS::Time
#define TIME_BEGIN namespace TIME {
#define TIME_END }
#define TIME_USING using namespace TIME

/* API */
#ifdef TIME_EXPORTS
#define TIME_API __declspec(dllexport)
#else
#define TIME_API __declspec(dllimport)
#endif