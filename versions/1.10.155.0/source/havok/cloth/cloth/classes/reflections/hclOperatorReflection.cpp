#include "f4_common.h"


// @f4 0x142b0a8f0
// `dynamic initializer for 'hclOperatorClass''   hcloperatorreflection.cpp:58
namespace f4m_142b0a900 {
extern unsigned char hclOperatorClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclOperatorClass()
{
    hkClass_ctor(hclOperatorClass_f, "hclOperator", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hclOperatorClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a900
