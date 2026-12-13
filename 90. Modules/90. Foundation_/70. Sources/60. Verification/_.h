/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>


/* DEFINES */
/* Namespace */
#define VERIFICATION VERITAS::Verification
#define VERIFICATION_BEGIN namespace VERIFICATION {
#define VERIFICATION_END }
#define VERIFICATION_USING using namespace VERIFICATION


VERIFICATION_BEGIN
/* TYPES */
class IVerify
{
public:
    /* CYCLES */
    virtual ~IVerify() = default;


    /* UTILITIES */
    virtual bool Verify() const = 0;
};
VERIFICATION_END