#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x14071dc30
// TESPackage::Revert   package.cpp:8229
namespace f4m_14071dc40 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x8];
	unsigned int u20;
};

struct Arg1
{
	char pad00[0x44];
	unsigned int u44;
};

extern unsigned __int64 DAT_1458cf080;
unsigned char TESDataHandler_IsFormIDCreated(unsigned __int64, unsigned int);

void TESPackage_Revert(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = TESDataHandler_IsFormIDCreated(DAT_1458cf080, apThis->u14);
	if (!(unsigned char)r0)
	{
	if ((apArg1->u44 & 0x80000000))
	{
	apThis->u20 = apThis->u20 & 0xffff7fff;
	}
	unsigned int v0 = apArg1->u44 >> 0x1e;
	if (((unsigned char)(v0) & 1))
	{
	apThis->u20 = apThis->u20 & 0xfffeffff;
	}
	}
}
}   // namespace f4m_14071dc40
