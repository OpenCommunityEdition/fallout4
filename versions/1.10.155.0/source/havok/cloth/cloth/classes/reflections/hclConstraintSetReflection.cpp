#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"

extern const hkClass hclConstraintSetClass;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hclConstraintSetMaxConstraintSetSizeEnumItems[] = {
    {128, "MAX_CONSTRAINT_SET_SIZE"},
};

static const hkInternalClassEnum hclConstraintSetEnums[] = {
    {"MaxConstraintSetSize", hclConstraintSetMaxConstraintSetSizeEnumItems, 1, 0, 0},
};

const hkClassEnum *hclConstraintSetMaxConstraintSetSizeEnum = reinterpret_cast<const hkClassEnum *>(&hclConstraintSetEnums[0]);

const hkInternalClassMember hclConstraintSet::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclConstraintSet, m_name), 0},
    {"type", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT32, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hclConstraintSet, m_type), 0},
};

const hkClass hclConstraintSetClass(
    "hclConstraintSet",
    &hkReferencedObjectClass,
    sizeof(hclConstraintSet),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hclConstraintSetEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hclConstraintSet::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hclConstraintSet::staticClass() {
    return hclConstraintSetClass;
}
