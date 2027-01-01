#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclObjectSpaceSkinPOperatorClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockPClass;
extern const hkClass hclObjectSpaceDeformerLocalBlockUnpackedPClass;
extern const hkClass hclObjectSpaceSkinOperatorClass;

extern const hkTypeInfo hclObjectSpaceSkinPOperatorTypeInfo;

static const hkInternalClassMember hclObjectSpaceSkinPOperatorClass_Members[] = {
    {"localPs", &hclObjectSpaceDeformerLocalBlockPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPOperator, m_localPs), 0},
    {"localUnpackedPs", &hclObjectSpaceDeformerLocalBlockUnpackedPClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hclObjectSpaceSkinPOperator, m_localUnpackedPs), 0},
};

const hkClass hclObjectSpaceSkinPOperatorClass(
    "hclObjectSpaceSkinPOperator",
    &hclObjectSpaceSkinOperatorClass,
    sizeof(hclObjectSpaceSkinPOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclObjectSpaceSkinPOperatorClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclObjectSpaceSkinPOperator::staticClass() {
    return hclObjectSpaceSkinPOperatorClass;
}

static void cleanupLoadedObjecthclObjectSpaceSkinPOperator(void *p) {
    static_cast<hclObjectSpaceSkinPOperator *>(p)->~hclObjectSpaceSkinPOperator();
}


