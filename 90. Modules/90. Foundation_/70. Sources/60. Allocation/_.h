/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
#define ALLOCATION VERITAS::Allocation
#define ALLOCATION_BEGIN namespace ALLOCATION {
#define ALLOCATION_END }
#define ALLOCATION_USING using namespace ALLOCATION


ALLOCATION_BEGIN
/* TYPES */
struct DefaultDeleter
{
    template<typename T>
    static void Delete(T* ptr) { delete ptr; }
};

struct NoneDeleter
{
    template<typename T>
    static void Delete(T* ptr) { }
};

struct ReleaseDeleter
{
    template<typename T>
    static void Delete(T* ptr) { ptr->Release(); }
};
ALLOCATION_END