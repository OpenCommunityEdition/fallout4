#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass hclObjectSpaceMeshMeshDeformOperatorClass;
extern const hkClassEnum *hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum;
extern const hkClass hclObjectSpaceDeformerClass;
extern const hkClass hclOperatorClass;

static const hkInternalClassEnumItem hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnumItems[] = {
    {0, "SCALE_NORMAL_IGNORE"},
    {1, "SCALE_NORMAL_APPLY"},
    {2, "SCALE_NORMAL_INVERT"},
};

static const hkInternalClassEnum hclObjectSpaceMeshMeshDeformOperatorEnums[] = {
    {"ScaleNormalBehaviour", hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnumItems, 3, 0, 0},
};

const hkClassEnum *hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum = reinterpret_cast<const hkClassEnum *>(&hclObjectSpaceMeshMeshDeformOperatorEnums[0]);

static const hkInternalClassMember hclObjectSpaceMeshMeshDeformOperatorClass_Members[] = {
    {"inputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformOperator, m_inputBufferIdx), 0},
    {"outputBufferIdx", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformOperator, m_outputBufferIdx), 0},
    {"scaleNormalBehaviour", 0, hclObjectSpaceMeshMeshDeformOperatorScaleNormalBehaviourEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformOperator, m_scaleNormalBehaviour), 0},
    {"inputTrianglesSubset", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformOperator, m_inputTrianglesSubset), 0},
    {"triangleFromMeshTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformOperator, m_triangleFromMeshTransforms), 0},
    {"objectSpaceDeformer", &hclObjectSpaceDeformerClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceMeshMeshDeformOperator, m_objectSpaceDeformer), 0},
};

const hkClass hclObjectSpaceMeshMeshDeformOperatorClass(
    "hclObjectSpaceMeshMeshDeformOperator",
    &hclOperatorClass,
    sizeof(hclObjectSpaceMeshMeshDeformOperator),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclObjectSpaceMeshMeshDeformOperatorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceMeshMeshDeformOperatorClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &hclObjectSpaceMeshMeshDeformOperator::staticClass() {
    return hclObjectSpaceMeshMeshDeformOperatorClass;
}
