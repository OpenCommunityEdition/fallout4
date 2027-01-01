#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/source/physics/constraint/motor/position/hkppositionconstraintmotor.h"

hkpConstraintMotor *hkpPositionConstraintMotor::clone() const {
    hkpPositionConstraintMotor *pcm = new hkpPositionConstraintMotor(*this);
    return pcm;
}
