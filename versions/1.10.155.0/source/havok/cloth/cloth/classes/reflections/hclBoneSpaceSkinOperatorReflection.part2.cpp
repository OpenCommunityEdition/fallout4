#include "f4_common.h"


// @f4 0x142b0a720
// `dynamic initializer for 'hclBoneSpaceSkinOperatorClass''   hclbonespaceskinoperatorreflection.cpp:63
namespace f4m_142b0a730 {
extern unsigned char hclBoneSpaceSkinOperatorClass_Members[];
extern unsigned char hclBoneSpaceSkinOperatorClass_f[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBoneSpaceSkinOperatorClass()
{
    hkClass_ctor(hclBoneSpaceSkinOperatorClass_f, "hclBoneSpaceSkinOperator", hclOperatorClass, 144, 0, 0, 0, 0, hclBoneSpaceSkinOperatorClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a730
