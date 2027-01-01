#include "havok/common/base/system/error/hkerror.h"
#include "havok/common/base/system/io/ostream/hkostream.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"
#include "havok/source/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"

namespace hkpConstraintDataUtils {

void convertToPowered(hkpConstraintData *data, hkpConstraintMotor *motor, hkBool enableMotors) {
    switch (data->getType()) {
    case 2:
        static_cast<hkpLimitedHingeConstraintData *>(data)->setMotor(motor);
        static_cast<hkpLimitedHingeConstraintData *>(data)->setMotorEnabled(0, enableMotors);
        return;
    case 7:
        static_cast<hkpRagdollConstraintData *>(data)->setTwistMotor(motor);
        static_cast<hkpRagdollConstraintData *>(data)->setPlaneMotor(motor);
        static_cast<hkpRagdollConstraintData *>(data)->setConeMotor(motor);
        static_cast<hkpRagdollConstraintData *>(data)->setMotorsEnabled(0, enableMotors);
        return;
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "Cannot convert constraint data to a powered constraint.";
        hkError::messageWarning(-1413866700, assertBuf, "Data\\hkpConstraintDataUtils.cpp", 66);
        return;
    }
    }
}

int getSizeOfRuntime(const hkpConstraintData *dataIn) {
    switch (const_cast<hkpConstraintData *>(dataIn)->getType()) {
    case 0:
        return 24;
    case 9:
    case 23:
    case 24:
        return 48;
    case 1:
        return 40;
    case 2:
        return 96;
    case 7:
        return 176;
    case 18:
    case 19:
        return 28;
    case 6:
        return 88;
    case 8:
    case 14:
    case 15:
        return 8;
    case 3:
        return 68;
    default:
        return 0;
    }
}

}  // namespace hkpConstraintDataUtils
