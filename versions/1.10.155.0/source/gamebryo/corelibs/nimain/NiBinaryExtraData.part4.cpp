#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"

// @f4 0x141bcfe90
// NiBinaryExtraData::CopyMembers   nibinaryextradata.cpp:29
namespace f4m_141bcfea0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

void NiExtraData_CopyMembers();
unsigned __int64 NiMalloc(unsigned __int64);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void NiBinaryExtraData_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	unsigned int v0 = apThis->u20;
	if (v0)
	{
	unsigned __int64 r1 = NiMalloc(v0);
	apArg1->u18 = r1;
	memcpy_s((void*)r1, apThis->u20, (const void*)apThis->u18, apThis->u20);
	unsigned int v1 = apThis->u20;
	apArg1->u20 = v1;
	return;
	}
	apArg1->u18 = 0;
	apArg1->u20 = 0;
}
}   // namespace f4m_141bcfea0
