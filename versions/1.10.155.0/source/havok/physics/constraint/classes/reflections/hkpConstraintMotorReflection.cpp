#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

extern hkClass hkpConstraintMotorClass;

const hkClass &hkpConstraintMotor::staticClass() {
    return hkpConstraintMotorClass;
}
