#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

extern hkClass hkpLimitedForceConstraintMotorClass;

const hkClass &hkpLimitedForceConstraintMotor::staticClass() {
    return hkpLimitedForceConstraintMotorClass;
}
