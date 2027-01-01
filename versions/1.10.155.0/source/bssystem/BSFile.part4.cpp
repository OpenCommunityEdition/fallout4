#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <wchar.h>
#include <stdlib.h>

// @f4 0x141b55ee0
// BSFile::AllocateBuffer   bsfile.cpp:1812
namespace f4m_141b55ef0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSFile_AllocateBuffer(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u30 = 0;
	}
	apThis->u10 = auiArg1;
	if (auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r3 = (unsigned __int64)DAT_1438cc980.Allocate(auiArg1, 0, false);
	apThis->u30 = r3;
	}
}
}   // namespace f4m_141b55ef0
