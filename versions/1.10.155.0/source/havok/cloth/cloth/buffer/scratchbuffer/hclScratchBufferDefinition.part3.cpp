#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f898d0
// hclScratchBufferDefinition::hclScratchBufferDefinition   hclscratchbufferdefinition.cpp:14
namespace f4m_141f898e0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned short u58;
};
extern void* DAT_142e8a830[];
void hclBufferDefinition_ctor(Object* apThis);

Object* hclScratchBufferDefinition_ctor(Object* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = DAT_142e8a830;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u18 = 6;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141f898e0
