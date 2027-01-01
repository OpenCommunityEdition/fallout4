#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1404ba2a0
// BGSMusicTrack::LoadConditions   bgsmusictrack.cpp:80
namespace f4m_1404ba2b0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void TESCondition_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 TESCondition_ctor(unsigned __int64);
void TESCondition_LoadCompact(unsigned __int64, unsigned __int64);

void BGSMusicTrack_LoadConditions(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	TESCondition_dtor(v0);
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r4 = (unsigned __int64)DAT_1438cc980.Allocate(8, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = TESCondition_ctor(r4);
	v1 = r5;
	}
	apThis->u10 = v1;
	TESCondition_LoadCompact(v1, auiArg1);
}
}   // namespace f4m_1404ba2b0
