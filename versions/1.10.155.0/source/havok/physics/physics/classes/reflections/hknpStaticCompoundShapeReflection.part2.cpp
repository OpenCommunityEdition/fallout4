#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b07020
// `dynamic initializer for 'hknpStaticCompoundShapeClass''   hknpstaticcompoundshapereflection.cpp:67
namespace f4m_142b07030 {
extern char hknpStaticCompoundShapeClass_f[];
extern char DAT_142e776a8[];
extern char hknpCompoundShapeClass[];
extern char hknpStaticCompoundShape_Members[];
extern char hknpStaticCompoundShape_Attributes[];
void hkClass_ctor(void*, void*, void*, unsigned int, unsigned __int64, unsigned int, unsigned __int64, unsigned int, void*, unsigned int, unsigned __int64, void*, unsigned int, unsigned int);

void init_hknpStaticCompoundShapeClass()
{
	hkClass_ctor(hknpStaticCompoundShapeClass_f, DAT_142e776a8, hknpCompoundShapeClass, 0xd0, 0, 0, 0, 0, hknpStaticCompoundShape_Members, 1, 0, hknpStaticCompoundShape_Attributes, 0, 1);
}
}   // namespace f4m_142b07030
