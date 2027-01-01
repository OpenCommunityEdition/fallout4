#include "havok/common/base/reflection/hkclass.h"
#include "havok/physics/constraint/motor/callback/hkpcallbackconstraintmotor.h"

extern hkClass hkpCallbackConstraintMotorClass;

const hkClass &hkpCallbackConstraintMotor::staticClass() {
    return hkpCallbackConstraintMotorClass;
}
