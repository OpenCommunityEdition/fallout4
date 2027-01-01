#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include <Windows.h>

// @f4 0x1407b03a0
// BGSDistantTreeBlock::CompressInstance   bgsdistanttreeblock.cpp:643
namespace f4m_1407b03b0 {
struct Object;
struct Arg1;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	unsigned int u14;
	char pad18[0x4];
	unsigned char u1c;
};

struct Arg1
{
	unsigned int u0;
	unsigned short u4;
	unsigned short u6;
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
	unsigned char ue;
};

unsigned short BSUtilities_ConvertFloatToHalf(float);

void BGSDistantTreeBlock_CompressInstance(Object* apThis, Arg1* apArg1)
{
	unsigned short r0 = BSUtilities_ConvertFloatToHalf(apThis->f0);
	apArg1->u4 = (unsigned short)r0;
	unsigned __int64 v0 = r0;
	unsigned short r1 = BSUtilities_ConvertFloatToHalf(apThis->f4);
	apArg1->u6 = (unsigned short)r1;
	unsigned __int64 v1 = r1;
	unsigned short r2 = BSUtilities_ConvertFloatToHalf(apThis->f8);
	apArg1->u8 = (unsigned short)r2;
	unsigned __int64 v2 = r2;
	unsigned short r3 = BSUtilities_ConvertFloatToHalf(apThis->f10);
	apArg1->uc = (unsigned short)r3;
	unsigned __int64 v3 = r3;
	float v4 = apThis->fc;
	unsigned short r4 = BSUtilities_ConvertFloatToHalf(v4);
	apArg1->ua = (unsigned short)r4;
	apArg1->u0 = apThis->u14;
	unsigned char v5 = apThis->u1c;
	apArg1->ue = (unsigned char)v5;
}
}   // namespace f4m_1407b03b0
