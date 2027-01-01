#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae30d0
// `dynamic initializer for 'hkBaseObjectClass''   baseobjecthkbaseobjectreflection.cpp:53
namespace f4m_142ae30e0 {
extern unsigned char hkBaseObjectClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, uint32_t, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkBaseObjectClass()
{
    hkClass_ctor(hkBaseObjectClass_f, "hkBaseObject", 0, 8, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae30e0
