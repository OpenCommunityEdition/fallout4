#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/constraint/data/wrapper/hkpwrappedconstraintdata.h"

extern const hkClass hkpWrappedConstraintDataClass;
extern const hkClass hkpConstraintDataClass;

const hkInternalClassMember hkpWrappedConstraintData::Members[] = {
    {"constraintData", &hkpConstraintDataClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkpWrappedConstraintData, m_constraintData), 0},
};

const hkClass hkpWrappedConstraintDataClass(
    "hkpWrappedConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpWrappedConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpWrappedConstraintData::Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpWrappedConstraintData::staticClass() {
    return hkpWrappedConstraintDataClass;
}
