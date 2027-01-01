#include "f4_common.h"


// @f4 0x142b0a6a0
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformOperatorClass''   hclbonespacemeshmeshdeformoperatorreflection.cpp:79
namespace f4m_142b0a6b0 {
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorEnums[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass_Members_f[];
extern unsigned char hclBoneSpaceMeshMeshDeformOperatorClass_f[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBoneSpaceMeshMeshDeformOperatorClass()
{
    hkClass_ctor(hclBoneSpaceMeshMeshDeformOperatorClass_f, "hclBoneSpaceMeshMeshDeformOperator", hclOperatorClass, 152, 0, 0, hclBoneSpaceMeshMeshDeformOperatorEnums, 1, hclBoneSpaceMeshMeshDeformOperatorClass_Members_f, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a6b0

// @f4 0x142b0a710
// `dynamic initializer for 'hclBoneSpaceMeshMeshDeformOperatorClass_Members''   hclbonespacemeshmeshdeformoperatorreflection.cpp:60
namespace f4m_142b0a720 {
extern uint64_t hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern uint64_t DAT_14385f880;

// src: REASONED; Copies the static scalar value.
void init_hclBoneSpaceMeshMeshDeformOperatorClass_Members() {
    DAT_14385f880 = hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
}
}   // namespace f4m_142b0a720
