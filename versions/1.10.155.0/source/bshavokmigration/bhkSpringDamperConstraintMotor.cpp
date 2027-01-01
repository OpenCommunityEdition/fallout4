#include "bshavokmigration/bhklimitedforceconstraintmotor.h"
#include "bshavokmigration/bhkspringdamperconstraintmotor.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/physics/constraint/motor/springdamper/hkpspringdamperconstraintmotor.h"
#include "havok/source/physics/constraint/motor/springdamper/hkpspringdamperconstraintmotor.h"

bhkSpringDamperConstraintMotor::bhkSpringDamperConstraintMotor() {
}

bhkSpringDamperConstraintMotor::~bhkSpringDamperConstraintMotor() {
}

void bhkSpringDamperConstraintMotor::LoadBinary(NiStream &arStream) {
    bhkLimitedForceConstraintMotor::LoadBinary(arStream, *this);
    NiStreamLoadBinary(arStream, m_springConstant);
    NiStreamLoadBinary(arStream, m_springDamping);
}

void bhkSpringDamperConstraintMotor::SaveBinary(NiStream &arStream) {
    bhkLimitedForceConstraintMotor::SaveBinary(arStream, *this);
    NiStreamSaveBinary(arStream, m_springConstant);
    NiStreamSaveBinary(arStream, m_springDamping);
}
