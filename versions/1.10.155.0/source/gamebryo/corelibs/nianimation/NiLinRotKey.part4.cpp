#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c4fa10
// NiLinRotKey::Copy   nilinrotkey.cpp:43
namespace f4m_141c4fa20 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiLinRotKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c4fa20

// @f4 0x141c4fe40
// NiLinRotKey::`vector deleting destructor'
namespace f4m_141c4fe50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiLinRotKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c4fe50

// @f4 0x142af2100
// `dynamic initializer for 'theNiLinRotKeyautoloader''   nilinrotkey.cpp:20
namespace f4m_142af2110 {
extern uint32_t NiLinRotKeyautoloaderresult;
uint32_t NiLinRotKey_RegisterLoader();

void init_theNiLinRotKeyautoloader()
{
    NiLinRotKeyautoloaderresult = NiLinRotKey_RegisterLoader();
}
}   // namespace f4m_142af2110
