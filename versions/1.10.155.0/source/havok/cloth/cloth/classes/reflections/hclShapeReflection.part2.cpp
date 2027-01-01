#include "f4_common.h"


// @f4 0x142b0a960
// `dynamic initializer for 'hclShapeClass''   hclshapereflection.cpp:83
namespace f4m_142b0a970 {
extern unsigned char hclShapeClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclShapeClass()
{
    hkClass_ctor(hclShapeClass_f, "hclShape", hkReferencedObjectClass_f, 24, 0, 0, 0, 0, hclShapeClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a970
