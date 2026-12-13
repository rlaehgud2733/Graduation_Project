/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <cassert>


/* DEFINES */
#ifdef VERITAS_DEBUG
#define ASSERT(expression) assert(expression)
#else
#define ASSERT(expression) (expression)
#endif
#define ASSERT_DEBUG(expression) assert(expression)