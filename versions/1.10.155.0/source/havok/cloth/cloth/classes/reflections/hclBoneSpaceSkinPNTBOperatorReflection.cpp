#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpntboperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceSkinPNTBOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNTBClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass;
extern const hkClass hclBoneSpaceSkinOperatorClass;

extern const hkTypeInfo hclBoneSpaceSkinPNTBOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceSkinPNTBOperatorClass_Members[] = {
    {"localPNTBs", &hclBoneSpaceDeformerLocalBlockPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPNTBOperator, m_localPNTBs), 0},
    {"localUnpackedPNTBs", &hclBoneSpaceDeformerLocalBlockUnpackedPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPNTBOperator, m_localUnpackedPNTBs), 0},
};

const hkClass hclBoneSpaceSkinPNTBOperatorClass(
    "hclBoneSpaceSkinPNTBOperator",
    &hclBoneSpaceSkinOperatorClass,
    sizeof(hclBoneSpaceSkinPNTBOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceSkinPNTBOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceSkinPNTBOperator::staticClass() {
    return hclBoneSpaceSkinPNTBOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceSkinPNTBOperator(void *p) {
    static_cast<hclBoneSpaceSkinPNTBOperator *>(p)->~hclBoneSpaceSkinPNTBOperator();
}


