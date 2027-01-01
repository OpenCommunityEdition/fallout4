#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

extern const hkClass hkpLimitedForceConstraintMotorClass;
extern const hkClass hkpConstraintMotorClass;

static const hkInternalClassMember hkpLimitedForceConstraintMotorClass_Members[] = {
    {"minForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedForceConstraintMotor, m_minForce), 0},
    {"maxForce", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedForceConstraintMotor, m_maxForce), 0},
};

const hkClass hkpLimitedForceConstraintMotorClass(
    "hkpLimitedForceConstraintMotor",
    &hkpConstraintMotorClass,
    sizeof(hkpLimitedForceConstraintMotor),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLimitedForceConstraintMotorClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpLimitedForceConstraintMotor::staticClass() {
    return hkpLimitedForceConstraintMotorClass;
}
