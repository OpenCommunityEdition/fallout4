#include "f4_common.h"


// @f4 0x142b0a800
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformOperatorClass''   hclobjectspacemeshmeshdeformoperatorreflection.cpp:81
namespace f4m_142b0a810 {
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorEnums[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass_Members_f[];
extern unsigned char hclObjectSpaceMeshMeshDeformOperatorClass_f[];
extern unsigned char hclOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclObjectSpaceMeshMeshDeformOperatorClass()
{
    hkClass_ctor(hclObjectSpaceMeshMeshDeformOperatorClass_f, "hclObjectSpaceMeshMeshDeformOperator", hclOperatorClass, 168, 0, 0, hclObjectSpaceMeshMeshDeformOperatorEnums, 1, hclObjectSpaceMeshMeshDeformOperatorClass_Members_f, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0a810

// @f4 0x142b0a870
// `dynamic initializer for 'hclObjectSpaceMeshMeshDeformOperatorClass_Members''   hclobjectspacemeshmeshdeformoperatorreflection.cpp:61
namespace f4m_142b0a880 {
extern uint64_t hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern uint64_t DAT_14385f960;

// src: REASONED; Copies the static scalar value.
void init_hclObjectSpaceMeshMeshDeformOperatorClass_Members() {
    DAT_14385f960 = hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
}
}   // namespace f4m_142b0a880
