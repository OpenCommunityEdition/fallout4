#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/motor/springdamper/hkpspringdamperconstraintmotor.h"

extern hkClass hkpSpringDamperConstraintMotorClass;

const hkClass &hkpSpringDamperConstraintMotor::staticClass() {
    return hkpSpringDamperConstraintMotorClass;
}
