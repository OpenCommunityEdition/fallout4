#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141c4abb0
// NiBezFloatKey::RegisterLoader   nibezfloatkey.cpp:23
namespace f4m_141c4abc0 {
extern uint8_t bRegistered;
extern uint8_t DAT_145c0b7e2;

typedef void (*Fn)();
void NiBezFloatKey_CreateFromStream();
void NiBezFloatKey_SaveToStream();
void NiBezFloatKey_CreateArray();
void NiBezFloatKey_DeleteArray();
void NiBezFloatKey_Interpolate();
void NiBezFloatKey_Equal();
void NiBezFloatKey_Insert();
extern char NiBezFloatKey_Copy[];
extern char NiBezFloatKey_FillDerivedVals[];

extern Fn DAT_145c0aa70;
extern Fn DAT_145c0b5b0;
extern void* DAT_145c0ab90;
extern void* DAT_145c0b130;
extern void* DAT_145c0add0;
extern Fn DAT_145c0b250;
extern void* DAT_145c0aef0;
extern Fn DAT_145c0b370;
extern Fn DAT_145c0acb0;
extern Fn DAT_145c0b010;
extern void* DAT_145c0b6d0;
extern Fn DAT_145c0b490;

int NiBezFloatKey_RegisterLoader()
{
    if (bRegistered)
        return 0;
    bRegistered = 1;
    DAT_145c0aa70 = NiBezFloatKey_CreateFromStream;
    DAT_145c0b7e2 = 0x10;
    DAT_145c0b5b0 = NiBezFloatKey_SaveToStream;
    DAT_145c0ab90 = 0;
    DAT_145c0b130 = NiBezFloatKey_Copy;
    DAT_145c0add0 = 0;
    DAT_145c0b250 = NiBezFloatKey_CreateArray;
    DAT_145c0aef0 = 0;
    DAT_145c0b370 = NiBezFloatKey_DeleteArray;
    DAT_145c0acb0 = NiBezFloatKey_Interpolate;
    DAT_145c0b010 = NiBezFloatKey_Equal;
    DAT_145c0b6d0 = NiBezFloatKey_FillDerivedVals;
    DAT_145c0b490 = NiBezFloatKey_Insert;
    return 1;
}
}   // namespace f4m_141c4abc0

// @f4 0x141c4afa0
// NiBezFloatKey::Copy   nibezfloatkey.cpp:70
namespace f4m_141c4afb0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiBezFloatKey_Copy_2(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c4afb0

// @f4 0x141c4b3a0
// NiBezFloatKey::Interpolate   nibezfloatkey.cpp:59
namespace f4m_141c4b3b0 {
// Wrapper that evaluates a cubic blend from two float vectors and writes the
// result through the caller's out pointer.

struct Float4 {
    float x;
    float y;
    float z;
    float w;
};

float NiInterpScalar_Bezier(float scale, float a, float b, float c, float d);

float NiBezFloatKey_Interpolate(float scale, const Float4 *a, const Float4 *b, float *out)
{
    float y = a->y;
    float w = a->w;
    float v = b->y;
    float z = b->z;
    return *out = NiInterpScalar_Bezier(scale, y, w, v, z);
}
}   // namespace f4m_141c4b3b0

// @f4 0x141c4b490
// NiBezFloatKey::`vector deleting destructor'
namespace f4m_141c4b4a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiBezFloatKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c4b4a0

// @f4 0x142af1f10
// `dynamic initializer for 'theNiBezFloatKeyautoloader''   nibezfloatkey.cpp:23
namespace f4m_142af1f20 {
extern uint32_t NiBezFloatKeyautoloaderresult;
uint32_t NiBezFloatKey_RegisterLoader();

void init_theNiBezFloatKeyautoloader()
{
    NiBezFloatKeyautoloaderresult = NiBezFloatKey_RegisterLoader();
}
}   // namespace f4m_142af1f20
