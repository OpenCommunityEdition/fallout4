#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinpoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclBoneSpaceSkinPOperatorClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockPClass;
extern const hkClass hclBoneSpaceDeformerLocalBlockUnpackedPClass;
extern const hkClass hclBoneSpaceSkinOperatorClass;

extern const hkTypeInfo hclBoneSpaceSkinPOperatorTypeInfo;

static const hkInternalClassMember hclBoneSpaceSkinPOperatorClass_Members[] = {
    {"localPs", &hclBoneSpaceDeformerLocalBlockPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPOperator, m_localPs), 0},
    {"localUnpackedPs", &hclBoneSpaceDeformerLocalBlockUnpackedPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclBoneSpaceSkinPOperator, m_localUnpackedPs), 0},
};

const hkClass hclBoneSpaceSkinPOperatorClass(
    "hclBoneSpaceSkinPOperator",
    &hclBoneSpaceSkinOperatorClass,
    sizeof(hclBoneSpaceSkinPOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclBoneSpaceSkinPOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclBoneSpaceSkinPOperator::staticClass() {
    return hclBoneSpaceSkinPOperatorClass;
}

static void cleanupLoadedObjecthclBoneSpaceSkinPOperator(void *p) {
    static_cast<hclBoneSpaceSkinPOperator *>(p)->~hclBoneSpaceSkinPOperator();
}


