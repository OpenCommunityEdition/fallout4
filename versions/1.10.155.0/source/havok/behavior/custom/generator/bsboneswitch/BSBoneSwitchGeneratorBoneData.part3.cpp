#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f62190
// BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData   bsboneswitchgeneratorbonedata.cpp:28
namespace f4m_141f621a0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};
extern void* DAT_142ea4108[];

Object* BSBoneSwitchGeneratorBoneData_ctor(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = DAT_142ea4108;
	return apThis;
}
}   // namespace f4m_141f621a0
