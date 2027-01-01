#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"

extern const hkClass hclBoneSpaceSkinOperatorClass;
extern const hkClass hclBoneSpaceDeformerClass;
extern const hkClass hclOperatorClass;

static const hkInternalClassMember hclBoneSpaceSkinOperatorClass_Members[] = {
    {"transformSubset", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinOperator, m_transformSubset), 0},
    {"outputBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinOperator, m_outputBufferIndex), 0},
    {"transformSetIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinOperator, m_transformSetIndex), 0},
    {"boneSpaceDeformer", &hclBoneSpaceDeformerClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinOperator, m_boneSpaceDeformer), 0},
};

const hkClass hclBoneSpaceSkinOperatorClass(
    "hclBoneSpaceSkinOperator",
    &hclOperatorClass,
    sizeof(hclBoneSpaceSkinOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceSkinOperatorClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceSkinOperator::staticClass() {
    return hclBoneSpaceSkinOperatorClass;
}
