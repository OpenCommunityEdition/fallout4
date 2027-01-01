#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1428db8c0
// BSShadowParabolicLight::`scalar deleting destructor'
namespace f4m_1428db8d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSShadowParabolicLight_dtor(void*, int);

void* BSShadowParabolicLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSShadowParabolicLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1428db8d0

// @f4 0x142c0bc00
// `BSShadowParabolicLight::Accumulate'::`7'::`dynamic atexit destructor for 'kpbculler''
namespace f4m_142c0bc10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kpbculler_f;
void BSParabolicCullingProcess_dtor(void *object);

void Accumulate_7_destroy_kpbculler() { BSParabolicCullingProcess_dtor(&kpbculler_f); }
}   // namespace f4m_142c0bc10
