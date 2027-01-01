#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass hclObjectSpaceSkinOperatorClass;
extern const hkClass hclObjectSpaceDeformerClass;
extern const hkClass hclOperatorClass;

static const hkInternalClassMember hclObjectSpaceSkinOperatorClass_Members[] = {
    {"boneFromSkinMeshTransforms", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_MATRIX4, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinOperator, m_boneFromSkinMeshTransforms), 0},
    {"transformSubset", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinOperator, m_transformSubset), 0},
    {"outputBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinOperator, m_outputBufferIndex), 0},
    {"transformSetIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinOperator, m_transformSetIndex), 0},
    {"objectSpaceDeformer", &hclObjectSpaceDeformerClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinOperator, m_objectSpaceDeformer), 0},
};

const hkClass hclObjectSpaceSkinOperatorClass(
    "hclObjectSpaceSkinOperator",
    &hclOperatorClass,
    sizeof(hclObjectSpaceSkinOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceSkinOperatorClass_Members),
    5,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceSkinOperator::staticClass() {
    return hclObjectSpaceSkinOperatorClass;
}
