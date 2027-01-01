#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c51cf0
// NiStepRotKey::Copy   nisteprotkey.cpp:43
namespace f4m_141c51d00 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiStepRotKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c51d00

// @f4 0x141c52150
// NiStepRotKey::`vector deleting destructor'
namespace f4m_141c52160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepRotKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c52160

// @f4 0x142af21f0
// `dynamic initializer for 'theNiStepRotKeyautoloader''   nisteprotkey.cpp:20
namespace f4m_142af2200 {
extern uint32_t NiStepRotKeyautoloaderresult;
uint32_t NiStepRotKey_RegisterLoader();

void init_theNiStepRotKeyautoloader()
{
    NiStepRotKeyautoloaderresult = NiStepRotKey_RegisterLoader();
}
}   // namespace f4m_142af2200
