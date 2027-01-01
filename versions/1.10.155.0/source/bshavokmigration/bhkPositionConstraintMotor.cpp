#include "bshavokmigration/bhklimitedforceconstraintmotor.h"
#include "bshavokmigration/bhkpositionconstraintmotor.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/motor/position/hkppositionconstraintmotor.h"
#include "havok/source/physics/constraint/motor/position/hkppositionconstraintmotor.h"

bhkPositionConstraintMotor::bhkPositionConstraintMotor() : hkpPositionConstraintMotor(0.0f) {}

bhkPositionConstraintMotor::~bhkPositionConstraintMotor() {
}

void bhkPositionConstraintMotor::LoadBinary(NiStream &arStream) {
    bhkLimitedForceConstraintMotor::LoadBinary(arStream, *this);
    NiStreamLoadBinary(arStream, m_tau);
    NiStreamLoadBinary(arStream, m_damping);
    NiStreamLoadBinary(arStream, m_proportionalRecoveryVelocity);
    NiStreamLoadBinary(arStream, m_constantRecoveryVelocity);
}

void bhkPositionConstraintMotor::SaveBinary(NiStream &arStream) {
    bhkLimitedForceConstraintMotor::SaveBinary(arStream, *this);
    NiStreamSaveBinary(arStream, m_tau);
    NiStreamSaveBinary(arStream, m_damping);
    NiStreamSaveBinary(arStream, m_proportionalRecoveryVelocity);
    NiStreamSaveBinary(arStream, m_constantRecoveryVelocity);
}
