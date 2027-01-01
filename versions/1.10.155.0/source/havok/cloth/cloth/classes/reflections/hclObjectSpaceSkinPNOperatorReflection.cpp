#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpnoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceSkinPNOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNClass;
extern const hkClass hclObjectSpaceSkinOperatorClass;

extern const hkTypeInfo hclObjectSpaceSkinPNOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceSkinPNOperatorClass_Members[] = {
    {"localPNs", &hclObjectSpaceDeformerLocalBlockPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPNOperator, m_localPNs), 0},
    {"localUnpackedPNs", &hclObjectSpaceDeformerLocalBlockUnpackedPNClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPNOperator, m_localUnpackedPNs), 0},
};

const hkClass hclObjectSpaceSkinPNOperatorClass(
    "hclObjectSpaceSkinPNOperator",
    &hclObjectSpaceSkinOperatorClass,
    sizeof(hclObjectSpaceSkinPNOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceSkinPNOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceSkinPNOperator::staticClass() {
    return hclObjectSpaceSkinPNOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceSkinPNOperator(void *p) {
    static_cast<hclObjectSpaceSkinPNOperator *>(p)->~hclObjectSpaceSkinPNOperator();
}


