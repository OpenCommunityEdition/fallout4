#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bspathfinding/movementdefines.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace MovementUtils { void ComputeRotationFromDirection(const NiPoint3 &, NiMatrix3 &); }
namespace MovementUtils { float ComputeCurrentSpeedForNormalizedDirection(const NiPoint3 &, const Movement::MaxSpeeds &, float &, float &); }

namespace MovementUtils {

void ComputeEulerAnglesFromDirection(const NiPoint3 &arDirection, NiPoint3 &arOutEuler) {
    NiMatrix3 kMatrix3;
    ComputeRotationFromDirection(arDirection, kMatrix3);
    kMatrix3.ToEulerAnglesZXY(arOutEuler.z, arOutEuler.x, arOutEuler.y);
}

float ComputeHeadingFromVector(const NiPoint3 &aVector) {
    return atan2f(aVector.x, aVector.y);
}

float ComputeAngleBetweenVectors(const NiPoint3 &aVector1, const NiPoint3 &aVector2) {
    if (aVector1.y * aVector2.y + aVector1.x * aVector2.x + aVector1.z * aVector2.z > -1.0f) {
        if (aVector1.y * aVector2.y + aVector1.x * aVector2.x + aVector1.z * aVector2.z < 1.0f)
            return acosf(aVector1.y * aVector2.y + aVector1.x * aVector2.x + aVector1.z * aVector2.z);
        return 0.0f;
    }
    return 3.1415927f;
}

float ComputeCurrentSpeedForNormalizedDirection(const NiPoint3 &arSpeedVector, const Movement::MaxSpeeds &arCurrentMaxSpeeds) {
    float fValue;
    float fValue2;
    return ComputeCurrentSpeedForNormalizedDirection(arSpeedVector, arCurrentMaxSpeeds, fValue, fValue2);
}

float ComputeNormalizedRotationSpeedForCurrentSpeed(float afForwardSpeed) {
    if (afForwardSpeed <= 2.0f) {
        if (afForwardSpeed < 1.0f)
            return 1.0f;
        return afForwardSpeed;
    }
    return 2.0f;
}

float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC) {
    if (abSprintingC && afSpeedC >= 1.99f)
        return arCurrentMaxSpeedsC.Speeds[2][3];
    if (afSpeedC <= 1.0f)
        return afSpeedC * arCurrentMaxSpeedsC.Speeds[2][1];
    if (afSpeedC <= 2.0f)
        return (2.0f - afSpeedC) * arCurrentMaxSpeedsC.Speeds[2][1] + (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.Speeds[2][2];
    return (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.Speeds[2][2];
}

void GetMaxRotationSpeedFromNormalizedSpeed(float afNormalizedSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC,
                                            NiPoint3 &arOutMaxRotationSpeed) {
    if (afNormalizedSpeedC <= 1.0f) {
        arOutMaxRotationSpeed.x = arCurrentMaxSpeedsC.Speeds[4][1];
        arOutMaxRotationSpeed.y = arCurrentMaxSpeedsC.Speeds[5][1];
        arOutMaxRotationSpeed.z = arCurrentMaxSpeedsC.Speeds[6][1];
    } else if (afNormalizedSpeedC <= 2.0f) {
        arOutMaxRotationSpeed.x =
            (afNormalizedSpeedC - 1.0f) * arCurrentMaxSpeedsC.Speeds[4][2] + (2.0f - afNormalizedSpeedC) * arCurrentMaxSpeedsC.Speeds[4][1];
        arOutMaxRotationSpeed.y =
            (afNormalizedSpeedC - 1.0f) * arCurrentMaxSpeedsC.Speeds[5][2] + (2.0f - afNormalizedSpeedC) * arCurrentMaxSpeedsC.Speeds[5][1];
        arOutMaxRotationSpeed.z =
            (afNormalizedSpeedC - 1.0f) * arCurrentMaxSpeedsC.Speeds[6][2] + (2.0f - afNormalizedSpeedC) * arCurrentMaxSpeedsC.Speeds[6][1];
    } else {
        arOutMaxRotationSpeed.x = arCurrentMaxSpeedsC.Speeds[4][2];
        arOutMaxRotationSpeed.y = arCurrentMaxSpeedsC.Speeds[5][2];
        arOutMaxRotationSpeed.z = arCurrentMaxSpeedsC.Speeds[6][2];
    }
}

float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds) {
    return afAcceleration * arCurrentMaxSpeeds.Speeds[2][2];
}

float CalcTimeDeltaAdjustedGain(float afGain, float afTimeStep) {
    if (afGain * afTimeStep * 30.0f <= 1.0f) {
        if (afGain * afTimeStep * 30.0f < 0.0f)
            return 0.0f;
        return afGain * afTimeStep * 30.0f;
    }
    return 1.0f;
}

float InterpolateValue(float afSource, float afTarget, float afGain) {
    return (afTarget - afSource) * afGain + afSource;
}

void InterpolateVector(const NiPoint3 &arSourceC, const NiPoint3 &arTargetC, float afGain, NiPoint3 &arOut) {
    arOut.x = (arTargetC.x - arSourceC.x) * afGain + arSourceC.x;
    arOut.y = (arTargetC.y - arSourceC.y) * afGain + arSourceC.y;
    arOut.z = (arTargetC.z - arSourceC.z) * afGain + arSourceC.z;
}

}  // namespace MovementUtils
