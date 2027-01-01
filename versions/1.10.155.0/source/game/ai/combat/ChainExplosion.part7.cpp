#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x140d21a60
// IExplosionFactory::`scalar deleting destructor'
namespace f4m_140d21a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void IExplosionFactory_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IExplosionFactory_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IExplosionFactory_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d21a70
