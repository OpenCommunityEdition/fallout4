#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpnoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceSkinPNOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNClass;
extern const hkClass hclBoneSpaceSkinOperatorClass;

extern const hkTypeInfo hclBoneSpaceSkinPNOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceSkinPNOperatorClass_Members[] = {
    {"localPNs", &hclBoneSpaceDeformerLocalBlockPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPNOperator, m_localPNs), 0},
    {"localUnpackedPNs", &hclBoneSpaceDeformerLocalBlockUnpackedPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPNOperator, m_localUnpackedPNs), 0},
};

const hkClass hclBoneSpaceSkinPNOperatorClass(
    "hclBoneSpaceSkinPNOperator",
    &hclBoneSpaceSkinOperatorClass,
    sizeof(hclBoneSpaceSkinPNOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceSkinPNOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceSkinPNOperator::staticClass() {
    return hclBoneSpaceSkinPNOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceSkinPNOperator(void *p) {
    static_cast<hclBoneSpaceSkinPNOperator *>(p)->~hclBoneSpaceSkinPNOperator();
}


