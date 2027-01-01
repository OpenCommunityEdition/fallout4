#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e139f0
// finishLoadedObjecthkaQuantizedAnimation   hkaquantizedanimationreflection.cpp:123
namespace f4m_141e13a00 {
extern void* DAT_142e999f8;

void hkaQuantizedAnimation_handleEndian(void* object);

void finishLoadedObjecthkaQuantizedAnimation_f(void* object, int flags)
{
    if (!object)
        return;

    *(void**)object = &DAT_142e999f8;

    if (flags != 0)
        hkaQuantizedAnimation_handleEndian(object);
}
}   // namespace f4m_141e13a00

// @f4 0x141e13a30
// hkaQuantizedAnimation::hkaQuantizedAnimation   hkaquantizedanimation.h:300
namespace f4m_141e13a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e999f8[];
void hkaQuantizedAnimation_handleEndian(Object*, int);

void* hkaQuantizedAnimation_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e999f8;
    if (apArg2 != 0)
    {
        hkaQuantizedAnimation_handleEndian(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141e13a40
