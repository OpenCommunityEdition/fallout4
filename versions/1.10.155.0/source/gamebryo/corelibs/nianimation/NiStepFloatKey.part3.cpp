#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x141c50f10
// NiStepFloatKey::Copy   nistepfloatkey.cpp:63
namespace f4m_141c50f20 {
void NiStepFloatKey_Copy(unsigned* dest, const unsigned* source)
{
    dest[0] = source[0];
    dest[1] = source[1];
}
}   // namespace f4m_141c50f20

// @f4 0x141c511d0
// NiStepFloatKey::Interpolate   nistepfloatkey.cpp:52
namespace f4m_141c511e0 {
struct Entry_141c511e0 { unsigned unknown; unsigned value; };
extern const float DAT_142c48d60;

void NiStepFloatKey_Interpolate(float weight, const Entry_141c511e0* left, const Entry_141c511e0* right, unsigned* result)
{
    if (!(weight >= DAT_142c48d60))
        *result = left->value;
    else
        *result = right->value;
}
}   // namespace f4m_141c511e0

// @f4 0x141c51250
// NiStepFloatKey::`vector deleting destructor'
namespace f4m_141c51260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepFloatKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c51260

// @f4 0x142af2160
// `dynamic initializer for 'theNiStepFloatKeyautoloader''   nistepfloatkey.cpp:23
namespace f4m_142af2170 {
extern uint32_t NiStepFloatKeyautoloaderresult;
uint32_t NiStepFloatKey_RegisterLoader();

void init_theNiStepFloatKeyautoloader()
{
    NiStepFloatKeyautoloaderresult = NiStepFloatKey_RegisterLoader();
}
}   // namespace f4m_142af2170
