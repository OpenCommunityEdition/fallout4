#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8030
// BSPSysLODModifier::BSPSysLODModifier   bspsyslodmodifier.cpp:45
namespace f4m_1428c8040 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};
extern void* DAT_14309d838[];
void NiPSysModifier_ctor(Object* apThis);

Object* BSPSysLODModifier_ctor(Object* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = DAT_14309d838;
	apThis->u30 = 0x3f800000;
	apThis->u34 = 0x3f800000;
	apThis->u38 = 0x3f800000;
	apThis->u3c = 0x3f800000;
	return apThis;
}
}   // namespace f4m_1428c8040
