#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpntoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceSkinPNTOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPNTClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPNTClass;
extern const hkClass hclBoneSpaceSkinOperatorClass;

extern const hkTypeInfo hclBoneSpaceSkinPNTOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceSkinPNTOperatorClass_Members[] = {
    {"localPNTs", &hclBoneSpaceDeformerLocalBlockPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPNTOperator, m_localPNTs), 0},
    {"localUnpackedPNTs", &hclBoneSpaceDeformerLocalBlockUnpackedPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPNTOperator, m_localUnpackedPNTs), 0},
};

const hkClass hclBoneSpaceSkinPNTOperatorClass(
    "hclBoneSpaceSkinPNTOperator",
    &hclBoneSpaceSkinOperatorClass,
    sizeof(hclBoneSpaceSkinPNTOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceSkinPNTOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceSkinPNTOperator::staticClass() {
    return hclBoneSpaceSkinPNTOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceSkinPNTOperator(void *p) {
    static_cast<hclBoneSpaceSkinPNTOperator *>(p)->~hclBoneSpaceSkinPNTOperator();
}


