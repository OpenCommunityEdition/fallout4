#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/motor/velocity/hkpvelocityconstraintmotor.h"

extern hkClass hkpVelocityConstraintMotorClass;

const hkClass &hkpVelocityConstraintMotor::staticClass() {
    return hkpVelocityConstraintMotorClass;
}
