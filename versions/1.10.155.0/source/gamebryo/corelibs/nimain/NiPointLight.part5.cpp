#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141ba87b0
// NiPointLight::NiPointLight   nipointlight.cpp:26
namespace f4m_141ba87c0 {
struct Object
{
	void** pVtable;
	char pad08[0x168];
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
};
extern void* DAT_142e15878[];
void NiLight_ctor(Object* apThis);

Object* NiPointLight_ctor(Object* apThis)
{
	NiLight_ctor(apThis);
	apThis->pVtable = DAT_142e15878;
	apThis->u170 = 0;
	apThis->u174 = 0x3f800000;
	apThis->u178 = 0x40000000;
	return apThis;
}
}   // namespace f4m_141ba87c0

// @f4 0x141ba8820
// NiPointLight::`scalar deleting destructor'
namespace f4m_141ba8830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiLight_dtor(void*, int);

void* NiPointLight_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiLight_dtor(apArg1, apArg2);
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
}   // namespace f4m_141ba8830
