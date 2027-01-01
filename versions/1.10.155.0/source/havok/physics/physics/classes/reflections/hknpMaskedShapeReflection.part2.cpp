#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x142b11220
// `dynamic initializer for 'hknpMaskedShapeClass''   hknpmaskedshapereflection.cpp:139
namespace f4m_142b11230 {
extern unsigned char hknpMaskedShape_Attributes[];
extern unsigned char hknpMaskedShape_Members[];
extern unsigned char hknpDecoratorShapeClass[];
extern unsigned char hknpMaskedShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpMaskedShapeClass()
{
    hkClass_ctor(hknpMaskedShapeClass_f, "hknpMaskedShape", hknpDecoratorShapeClass, 112, 0, 0, 0, 0, hknpMaskedShape_Members, 4, 0, hknpMaskedShape_Attributes, 0, 0);
}
}   // namespace f4m_142b11230
