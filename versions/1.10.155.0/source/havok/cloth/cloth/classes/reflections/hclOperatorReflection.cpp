#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"

extern const hkClass hclOperatorClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassMember hclOperatorClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclOperator, m_name), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclOperator, m_type), 0},
};

const hkClass hclOperatorClass(
    "hclOperator",
    &hkReferencedObjectClass,
    sizeof(hclOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclOperatorClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclOperator::staticClass() {
    return hclOperatorClass;
}
