#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3e10
// `dynamic initializer for 'hknpShapeKeyMaskClass''   hknpshapekeymaskreflection.cpp:53
namespace f4m_142ae3e20 {
extern unsigned char hknpShapeKeyMaskClass_f[];
extern unsigned char hkBaseObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpShapeKeyMaskClass()
{
    hkClass_ctor(hknpShapeKeyMaskClass_f, "hknpShapeKeyMask", hkBaseObjectClass_f, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3e20
