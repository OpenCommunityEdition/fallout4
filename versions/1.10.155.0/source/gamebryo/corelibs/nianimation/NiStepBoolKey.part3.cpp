#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c504b0
// NiStepBoolKey::`vector deleting destructor'
namespace f4m_141c504c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepBoolKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c504c0

// @f4 0x142af2120
// `dynamic initializer for 'theNiStepBoolKeyautoloader''   nistepboolkey.cpp:23
namespace f4m_142af2130 {
extern uint32_t NiStepBoolKeyautoloaderresult;
uint32_t NiStepBoolKey_RegisterLoader();

void init_theNiStepBoolKeyautoloader()
{
    NiStepBoolKeyautoloaderresult = NiStepBoolKey_RegisterLoader();
}
}   // namespace f4m_142af2130
