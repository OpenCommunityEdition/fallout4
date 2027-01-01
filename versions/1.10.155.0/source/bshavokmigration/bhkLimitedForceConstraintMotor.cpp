#include "bshavokmigration/bhklimitedforceconstraintmotor.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/source/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"

void bhkLimitedForceConstraintMotor::LoadBinary(NiStream &arStream, hkpLimitedForceConstraintMotor &arMotor) {
    NiStreamLoadBinary(arStream, arMotor.m_minForce);
    NiStreamLoadBinary(arStream, arMotor.m_maxForce);
}

void bhkLimitedForceConstraintMotor::SaveBinary(NiStream &arStream, hkpLimitedForceConstraintMotor &arMotor) {
    NiStreamSaveBinary(arStream, arMotor.m_minForce);
    NiStreamSaveBinary(arStream, arMotor.m_maxForce);
}
