#include "f4_common.h"


// @f4 0x142b0e2c0
// `dynamic initializer for 'hknpHeightFieldShapeClass''   hknpheightfieldshapereflection.cpp:70
namespace f4m_142b0e2d0 {
extern unsigned char hknpHeightFieldShapeClass_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpHeightFieldShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpHeightFieldShapeClass()
{
    hkClass_ctor(hknpHeightFieldShapeClass_f, "hknpHeightFieldShape", hknpCompositeShapeClass, 240, 0, 0, 0, 0, hknpHeightFieldShapeClass_Members, 10, 0, 0, 0, 2);
}
}   // namespace f4m_142b0e2d0
