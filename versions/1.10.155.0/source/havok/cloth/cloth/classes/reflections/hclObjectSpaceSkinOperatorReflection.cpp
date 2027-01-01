#include "f4_common.h"


// @f4 0x142b0a880
// `dynamic initializer for 'hclObjectSpaceSkinOperatorClass''   hclobjectspaceskinoperatorreflection.cpp:65
namespace f4m_142b0a890 {
extern unsigned char hclObjectSpaceSkinOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass_f[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinOperatorClass_f, "hclObjectSpaceSkinOperator", hclOperatorClass, 160, 0, 0, 0, 0, hclObjectSpaceSkinOperatorClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a890
