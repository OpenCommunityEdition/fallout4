#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f89c70
// hclShadowBufferDefinition::hclShadowBufferDefinition   hclshadowbufferdefinition.cpp:14
namespace f4m_141f89c80 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned int u58;
};
extern void* DAT_142e8a998[];
void hclBufferDefinition_ctor(Object* apThis);

Object* hclShadowBufferDefinition_ctor(Object* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = DAT_142e8a998;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u18 = 7;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141f89c80

// @f4 0x141f89cc0
// hclShadowBufferDefinition::checkBufferValidity   hclshadowbufferdefinition.cpp:24
namespace f4m_141f89cd0 {
void hclBufferDefinition_checkBufferValidity(void*, void*);

void* hclShadowBufferDefinition_checkBufferValidity(void* apArg1, void* apArg2)
{
    hclBufferDefinition_checkBufferValidity(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141f89cd0
