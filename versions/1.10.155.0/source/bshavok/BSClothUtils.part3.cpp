#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141daaef0
// BSClothUtils::CacheCurrentAVObjectName   bsclothutils.cpp:2501
namespace f4m_141daaf00 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char CachedNameExtraDataNameSC_f[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NiStringExtraData_ctor(unsigned __int64, void*);
void NiExtraData_SetName(unsigned __int64, void*);
void NiObjectNET_AddExtraData(Object*, unsigned __int64);

void BSClothUtils_CacheCurrentAVObjectName(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = NiStringExtraData_ctor(r1, &apThis->k10);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	NiExtraData_SetName(v0, CachedNameExtraDataNameSC_f);
	NiObjectNET_AddExtraData(apThis, v0);
}
}   // namespace f4m_141daaf00
