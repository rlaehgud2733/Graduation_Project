#ifdef VERITAS_WIN
/* PRAGMAS */
#pragma once


/* INCLUDES */
#include <windows.h>
#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>
#include <90. Modules/60. Platform_/70. Sources/90. Environment/_.h>


/* DEFINES */
#ifdef VERITAS_DEBUG
#define ASSERT_WIN(expression) ASSERT(SUCCEEDED(expression))
#else
#define ASSERT_WIN(expression) (expression)
#endif
#define ASSERT_WIN_DEBUG(expression) ASSERT_DEBUG(SUCCEEDED(expression))
#endif