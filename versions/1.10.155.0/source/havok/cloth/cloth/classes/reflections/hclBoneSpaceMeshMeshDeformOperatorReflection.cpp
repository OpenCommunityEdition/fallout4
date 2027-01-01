#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass hclBoneSpaceMeshMeshDeformOperatorClass;
extern const hkClassEnum *hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern const hkClass hclBoneSpaceDeformerClass;
extern const hkClass hclOperatorClass;

static const hkInternalClassEnumItem hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnumItems[] = {
    {0, "SCALE_NORMAL_IGNORE"},
    {1, "SCALE_NORMAL_APPLY"},
    {2, "SCALE_NORMAL_INVERT"},
};

static const hkInternalClassEnum hclBoneSpaceMeshMeshDeformOperatorEnums[] = {
    {"ScaleNormalBehaviour", hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnumItems, 3, 0, 0},
};

const hkClassEnum *hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum = reinterpret_cast<const hkClassEnum *>(&hclBoneSpaceMeshMeshDeformOperatorEnums[0]);

static const hkInternalClassMember hclBoneSpaceMeshMeshDeformOperatorClass_Members[] = {
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformOperator, m_inputBufferIdx), 0},
    {"outputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformOperator, m_outputBufferIdx), 0},
    {"scaleNormalBehaviour", 0, hclBoneSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformOperator, m_scaleNormalBehaviour), 0},
    {"inputTrianglesSubset", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformOperator, m_inputTrianglesSubset), 0},
    {"boneSpaceDeformer", &hclBoneSpaceDeformerClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceMeshMeshDeformOperator, m_boneSpaceDeformer), 0},
};

const hkClass hclBoneSpaceMeshMeshDeformOperatorClass(
    "hclBoneSpaceMeshMeshDeformOperator",
    &hclOperatorClass,
    sizeof(hclBoneSpaceMeshMeshDeformOperator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclBoneSpaceMeshMeshDeformOperatorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceMeshMeshDeformOperatorClass_Members),
    5,
    0,
    0,
    0,
    0);

const hkClass &hclBoneSpaceMeshMeshDeformOperator::staticClass() {
    return hclBoneSpaceMeshMeshDeformOperatorClass;
}
