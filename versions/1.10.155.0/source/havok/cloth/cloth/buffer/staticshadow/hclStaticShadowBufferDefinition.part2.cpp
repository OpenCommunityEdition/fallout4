#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f8b890
// hclStaticShadowBufferDefinition::hclStaticShadowBufferDefinition   hclstaticshadowbufferdefinition.cpp:14
namespace f4m_141f8b8a0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	volatile unsigned int u18;
	char pad1c[0x2c];
	volatile unsigned __int64 u48;
	volatile unsigned int u50;
	volatile unsigned int u54;
	volatile unsigned __int64 u58;
	volatile unsigned int u60;
	volatile unsigned int u64;
	volatile unsigned __int64 u68;
	volatile unsigned int u70;
	volatile unsigned int u74;
	volatile unsigned __int64 u78;
	volatile unsigned int u80;
	volatile unsigned int u84;
	volatile unsigned __int64 u88;
	volatile unsigned int u90;
	volatile unsigned int u94;
};
extern void* DAT_142e8da18[];
void hclBufferDefinition_ctor(Object* apThis);

Object* hclStaticShadowBufferDefinition_ctor(Object* apThis)
{
	hclBufferDefinition_ctor(apThis);
	apThis->pVtable = DAT_142e8da18;
	apThis->u54 = 0x80000000;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u64 = 0x80000000;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u74 = 0x80000000;
	apThis->u78 = 0;
	apThis->u80 = 0;
	apThis->u84 = 0x80000000;
	apThis->u88 = 0;
	apThis->u90 = 0;
	apThis->u94 = 0x80000000;
	apThis->u18 = 8;
	return apThis;
}
}   // namespace f4m_141f8b8a0

// @f4 0x141f8b920
// hclStaticShadowBufferDefinition::checkBufferValidity   hclstaticshadowbufferdefinition.cpp:19
namespace f4m_141f8b930 {
void hclBufferDefinition_checkBufferValidity(void*, void*);

void* hclStaticShadowBufferDefinition_checkBufferValidity(void* apArg1, void* apArg2)
{
    hclBufferDefinition_checkBufferValidity(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141f8b930
