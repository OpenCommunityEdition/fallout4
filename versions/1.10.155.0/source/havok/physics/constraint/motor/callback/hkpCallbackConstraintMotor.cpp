#include "havok/physics/constraint/motor/callback/hkpcallbackconstraintmotor.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

hkpConstraintMotor *hkpCallbackConstraintMotor::clone() const {
    hkpCallbackConstraintMotor *m = new hkpCallbackConstraintMotor(*this);
    return m;
}
