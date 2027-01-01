#include "bshavokmigration/bhklimitedforceconstraintmotor.h"
#include "bshavokmigration/bhkvelocityconstraintmotor.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/motor/velocity/hkpvelocityconstraintmotor.h"
#include "havok/source/physics/constraint/motor/velocity/hkpvelocityconstraintmotor.h"

bhkVelocityConstraintMotor::~bhkVelocityConstraintMotor() {
}

void bhkVelocityConstraintMotor::LoadBinary(NiStream &arStream) {
    bhkLimitedForceConstraintMotor::LoadBinary(arStream, *this);
    NiStreamLoadBinary(arStream, m_tau);
    NiStreamLoadBinary(arStream, m_velocityTarget);
    NiStreamLoadBinary(arStream, m_useVelocityTargetFromConstraintTargets);
}

void bhkVelocityConstraintMotor::SaveBinary(NiStream &arStream) {
    bhkLimitedForceConstraintMotor::SaveBinary(arStream, *this);
    NiStreamSaveBinary(arStream, m_tau);
    NiStreamSaveBinary(arStream, m_velocityTarget);
    NiStreamSaveBinary(arStream, m_useVelocityTargetFromConstraintTargets);
}
