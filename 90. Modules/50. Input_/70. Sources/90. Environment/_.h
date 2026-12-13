/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Namespace */
#define INPUT VERITAS::Input
#define INPUT_BEGIN namespace INPUT {
#define INPUT_END }
#define INPUT_USING using namespace INPUT

/* API */
#ifdef INPUT_EXPORTS
#define INPUT_API __declspec(dllexport)
#else
#define INPUT_API __declspec(dllimport)
#endif