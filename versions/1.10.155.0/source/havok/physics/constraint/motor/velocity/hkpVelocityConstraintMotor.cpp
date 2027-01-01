#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/source/physics/constraint/motor/velocity/hkpvelocityconstraintmotor.h"

hkpConstraintMotor *hkpVelocityConstraintMotor::clone() const {
    hkpVelocityConstraintMotor *vcm = new hkpVelocityConstraintMotor(*this);
    return vcm;
}
