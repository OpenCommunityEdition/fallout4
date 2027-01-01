#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1fe0
// `dynamic initializer for 'hknpCompoundShapeClass''   hknpcompoundshapereflection.cpp:68
namespace f4m_142ae1ff0 {
extern unsigned char hknpCompoundShape_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpCompoundShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpCompoundShapeClass()
{
    hkClass_ctor(hknpCompoundShapeClass_f, "hknpCompoundShape", hknpCompositeShapeClass, 192, 0, 0, 0, 0, hknpCompoundShape_Members, 4, 0, 0, 0, 2);
}
}   // namespace f4m_142ae1ff0

// @f4 0x142ae2050
// `dynamic initializer for 'hknpCompoundShapeKeyMaskClass''   hknpcompoundshapereflection.cpp:96
namespace f4m_142ae2060 {
extern unsigned char hknpCompoundShapeKeyMaskClass_f[];
extern unsigned char hknpShapeKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpCompoundShapeKeyMaskClass()
{
    hkClass_ctor(hknpCompoundShapeKeyMaskClass_f, "hknpCompoundShapeKeyMask", hknpShapeKeyMaskClass, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2060
