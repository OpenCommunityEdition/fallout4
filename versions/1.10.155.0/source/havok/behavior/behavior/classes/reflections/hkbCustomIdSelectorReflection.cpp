#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af9680
// `dynamic initializer for 'hkbCustomIdSelectorClass''   hkbcustomidselectorreflection.cpp:52
namespace f4m_142af9690 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbCustomIdSelectorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbCustomIdSelectorClass()
{
    hkClass_ctor(hkbCustomIdSelectorClass_f, "hkbCustomIdSelector", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142af9690
