#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/physics/constraint/motor/position/hkppositionconstraintmotor.h"

extern hkClass hkpPositionConstraintMotorClass;

const hkClass &hkpPositionConstraintMotor::staticClass() {
    return hkpPositionConstraintMotorClass;
}
