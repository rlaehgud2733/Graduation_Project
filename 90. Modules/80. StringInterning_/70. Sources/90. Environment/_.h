/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
#ifdef STRING_INTERNING_EXPORTS
#define STRING_INTERNING_API __declspec(dllexport)
#else
#define STRING_INTERNING_API __declspec(dllimport)
#endif