#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpntoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceSkinPNTOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPNTClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPNTClass;
extern const hkClass hclObjectSpaceSkinOperatorClass;

extern const hkTypeInfo hclObjectSpaceSkinPNTOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceSkinPNTOperatorClass_Members[] = {
    {"localPNTs", &hclObjectSpaceDeformerLocalBlockPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPNTOperator, m_localPNTs), 0},
    {"localUnpackedPNTs", &hclObjectSpaceDeformerLocalBlockUnpackedPNTClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPNTOperator, m_localUnpackedPNTs), 0},
};

const hkClass hclObjectSpaceSkinPNTOperatorClass(
    "hclObjectSpaceSkinPNTOperator",
    &hclObjectSpaceSkinOperatorClass,
    sizeof(hclObjectSpaceSkinPNTOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceSkinPNTOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceSkinPNTOperator::staticClass() {
    return hclObjectSpaceSkinPNTOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceSkinPNTOperator(void *p) {
    static_cast<hclObjectSpaceSkinPNTOperator *>(p)->~hclObjectSpaceSkinPNTOperator();
}


