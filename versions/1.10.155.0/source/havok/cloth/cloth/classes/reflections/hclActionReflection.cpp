#include "f4_common.h"


// @f4 0x142b0a640
// `dynamic initializer for 'hclActionClass''   hclactionreflection.cpp:53
namespace f4m_142b0a650 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclActionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hclActionClass()
{
    hkClass_ctor(hclActionClass_f, "hclAction", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a650
