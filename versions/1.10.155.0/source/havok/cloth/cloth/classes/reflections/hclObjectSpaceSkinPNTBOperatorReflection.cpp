#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpntboperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceSkinPNTBOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNTBClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass;
extern const hkClass hclObjectSpaceSkinOperatorClass;

extern const hkTypeInfo hclObjectSpaceSkinPNTBOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceSkinPNTBOperatorClass_Members[] = {
    {"localPNTBs", &hclObjectSpaceDeformerLocalBlockPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPNTBOperator, m_localPNTBs), 0},
    {"localUnpackedPNTBs", &hclObjectSpaceDeformerLocalBlockUnpackedPNTBClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPNTBOperator, m_localUnpackedPNTBs), 0},
};

const hkClass hclObjectSpaceSkinPNTBOperatorClass(
    "hclObjectSpaceSkinPNTBOperator",
    &hclObjectSpaceSkinOperatorClass,
    sizeof(hclObjectSpaceSkinPNTBOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceSkinPNTBOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceSkinPNTBOperator::staticClass() {
    return hclObjectSpaceSkinPNTBOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator(void *p) {
    static_cast<hclObjectSpaceSkinPNTBOperator *>(p)->~hclObjectSpaceSkinPNTBOperator();
}


