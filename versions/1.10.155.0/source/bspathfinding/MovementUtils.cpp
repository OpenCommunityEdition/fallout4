#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/win32/bscoremath_win32.inl"
#include "bspathfinding/movementdefines.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"

namespace MovementUtils { float ComputeCurrentSpeedForDirection(const NiPoint3 &arDirectionVector, float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeeds); }
namespace MovementUtils { void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3 &arOutRotation); }
namespace MovementUtils { void ComputeRotationFromDirection(const NiPoint3 &, NiMatrix3 &); }
namespace MovementUtils { float ComputeCurrentSpeedForNormalizedDirection(const NiPoint3 &, const Movement::MaxSpeeds &, float &, float &); }

namespace MovementUtils {

void ComputeDirectionFromEulerAngles(const NiPoint3 &aAngles, NiPoint3 &arOutDirection) {
    float fValue = aAngles.z;
    float y = aAngles.x;
    float z = aAngles.y;
    NiMatrix3 rot;
    ComputeRotationFromEulerAngles(fValue, y, z, rot);
    rot.GetCol(1, arOutDirection);
}

void ComputeEulerAnglesFromDirection(const NiPoint3 &arDirection, NiPoint3 &arOutEuler) {
    NiMatrix3 kMatrix3;
    ComputeRotationFromDirection(arDirection, kMatrix3);
    kMatrix3.ToEulerAnglesZXY(arOutEuler.z, arOutEuler.x, arOutEuler.y);
}

float ComputeHeadingFromVector(const NiPoint3 &aVector) {
    return atan2f(aVector.x, aVector.y);
}

float ComputePitchOffsetBetweenVectors(const NiPoint3 &aVectorFrom, const NiPoint3 &aVectorTo) {
    float pitchOffset = BSATan2(aVectorTo.z, aVectorTo.XYLength());
    float fromPitch = BSATan2(aVectorFrom.z, aVectorFrom.XYLength());
    float diff = pitchOffset - fromPitch;
    if (diff < -3.1415927f)
        diff += 6.2831855f;
    if (diff > 3.1415927f)
        diff += -6.2831855f;
    return diff;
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

float ComputeCurrentSpeedForDirection(const NiPoint3 &arSpeedVector, const Movement::MaxSpeeds &arCurrentMaxSpeeds) {
    NiPoint3 unitVector = arSpeedVector;
    float fRecip = unitVector.Length();
    if (fRecip > 1e-06f) {
        float fValue = 1.0f / fRecip;
        unitVector.x *= fValue;
        unitVector.y *= fValue;
        unitVector.z *= fValue;
    } else {
        unitVector.x = 0.0f;
        unitVector.y = 0.0f;
        unitVector.z = 0.0f;
        fRecip = 0.0f;
    }
    float fSpeed = fRecip;
    return ComputeCurrentSpeedForDirection(unitVector, fSpeed, arCurrentMaxSpeeds);
}

float ComputeCurrentSpeedForDirection(const NiPoint3 &arDirectionVector, float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeeds) {
    float fretSpeed = fabsf(arDirectionVector.x);
    float fxSpeed = fabsf(arDirectionVector.y);
    if (fretSpeed + fxSpeed > 0.0f) {
        float fySpeed = arCurrentMaxSpeeds.Speeds[2][1];
        float fminSpeed = arCurrentMaxSpeeds.Speeds[2][2];
        float fmaxSpeed;
        if (afSpeedC <= fySpeed) {
            if (fySpeed > 0.0f)
                fmaxSpeed = afSpeedC / fySpeed;
            else
                fmaxSpeed = 0.0f;
        } else if (afSpeedC >= fminSpeed) {
            if (fminSpeed > 0.0f)
                fmaxSpeed = afSpeedC / fminSpeed + 1.0f;
            else
                fmaxSpeed = 0.0f;
        } else {
            float fdeltaMaxMin = fminSpeed - fySpeed;
            if (fdeltaMaxMin > 0.0f)
                fmaxSpeed = (afSpeedC - fySpeed) / fdeltaMaxMin + 1.0f;
            else
                fmaxSpeed = fySpeed;
        }
        int iX = arDirectionVector.x >= 0.0f;
        int iY;
        if (arDirectionVector.y < 0.0f)
            iY = 3;
        else
            iY = 2;
        float fSpeedX;
        if (fmaxSpeed <= 1.0f) {
            fSpeedX = fmaxSpeed * arCurrentMaxSpeeds.Speeds[iX][1];
        } else if (fmaxSpeed <= 2.0f)
            fSpeedX = (2.0f - fmaxSpeed) * arCurrentMaxSpeeds.Speeds[iX][1] + (fmaxSpeed - 1.0f) * arCurrentMaxSpeeds.Speeds[iX][2];
        else
            fSpeedX = (fmaxSpeed - 1.0f) * arCurrentMaxSpeeds.Speeds[iX][2];
        fSpeedX *= fretSpeed;
        float fSpeedY;
        if (fmaxSpeed <= 1.0f) {
            fSpeedY = fmaxSpeed * arCurrentMaxSpeeds.Speeds[iY][1];
        } else if (fmaxSpeed <= 2.0f)
            fSpeedY = (2.0f - fmaxSpeed) * arCurrentMaxSpeeds.Speeds[iY][1] + (fmaxSpeed - 1.0f) * arCurrentMaxSpeeds.Speeds[iY][2];
        else
            fSpeedY = (fmaxSpeed - 1.0f) * arCurrentMaxSpeeds.Speeds[iY][2];
        fSpeedY *= fxSpeed;
        return BSSqrt(fSpeedX * fSpeedX + fSpeedY * fSpeedY);
    }
    return 0.0f;
}

float ComputeNormalizedRotationSpeedForCurrentSpeed(float afForwardSpeed) {
    if (afForwardSpeed <= 2.0f) {
        if (afForwardSpeed < 1.0f)
            return 1.0f;
        return afForwardSpeed;
    }
    return 2.0f;
}

float LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC,
    float afAngularDistanceC) {
    if (afAngularDistanceC > 3.1415927f) {
        afAngularDistanceC = fmodf(afAngularDistanceC - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (afAngularDistanceC < -3.1415927f)
        afAngularDistanceC = fmodf(afAngularDistanceC - -3.1415927f, 6.2831855f) + 3.1415927f;
    float fadjustAmountC = fabsf(afRequestedAngularVelocityC);
    float fabsAngularVelocityToRequest = fadjustAmountC;
    float fwrappedAngularDistance = fabsf(afAngularDistanceC);
    float fspeedToReachTarget = fadjustAmountC > 0.0f ? -afMaxAccelerationC : afMaxAccelerationC;
    float facc = fspeedToReachTarget * -2.0f * fwrappedAngularDistance;
    if (facc >= 0.0f)
        fabsAngularVelocityToRequest = BSSqrt(facc);
    float fReduction = afFrameDeltaTimeC * 0.5f * afMaxAccelerationC;
    if (fabsAngularVelocityToRequest <= fReduction)
        fReduction = 0.0f;
    fabsAngularVelocityToRequest -= fReduction;
    float fResult = fadjustAmountC > fabsAngularVelocityToRequest ? fabsAngularVelocityToRequest : fadjustAmountC;
    if (afRequestedAngularVelocityC < 0.0f)
        fResult = -fResult;
    return fResult;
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

float DenormalizeSpeedForDirection(float afSpeedC, const Movement::SPEED_DIRECTION &areDirectionC,
    const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC) {
    if (areDirectionC == Movement::FORWARD && abSprintingC && afSpeedC >= 1.99f)
        return arCurrentMaxSpeedsC.Speeds[2][3];
    if (afSpeedC <= 1.0f)
        return afSpeedC * arCurrentMaxSpeedsC.Speeds[areDirectionC][1];
    if (afSpeedC <= 2.0f)
        return (2.0f - afSpeedC) * arCurrentMaxSpeedsC.Speeds[areDirectionC][1] + (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.Speeds[areDirectionC][2];
    return (afSpeedC - 1.0f) * arCurrentMaxSpeedsC.Speeds[areDirectionC][2];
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

float NormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC) {
    float fretSpeed = arCurrentMaxSpeedsC.Speeds[2][1];
    float fminSpeed = arCurrentMaxSpeedsC.Speeds[2][2];
    float fmaxSpeed = 0.0f;
    if (afCurrentSpeedC <= fretSpeed) {
        fmaxSpeed = fretSpeed > 0.0f ? afCurrentSpeedC / fretSpeed : 0.0f;
    } else if (afCurrentSpeedC >= fminSpeed) {
        fmaxSpeed = fminSpeed > 0.0f ? afCurrentSpeedC / fminSpeed + 1.0f : 0.0f;
    } else {
        float fdeltaMaxMin = fminSpeed - fretSpeed;
        fmaxSpeed = fdeltaMaxMin > 0.0f ? (afCurrentSpeedC - fretSpeed) / fdeltaMaxMin + 1.0f : fretSpeed;
    }
    float speed = fmaxSpeed;
    NiPoint3 maxRotationSpeed;
    if (speed <= 1.0f) {
        maxRotationSpeed.x = arCurrentMaxSpeedsC.Speeds[4][1];
        maxRotationSpeed.y = arCurrentMaxSpeedsC.Speeds[5][1];
        maxRotationSpeed.z = arCurrentMaxSpeedsC.Speeds[6][1];
    } else if (speed <= 2.0f) {
        float walk = 2.0f - speed;
        float run = speed - 1.0f;
        maxRotationSpeed.x = walk * arCurrentMaxSpeedsC.Speeds[4][1] + run * arCurrentMaxSpeedsC.Speeds[4][2];
        maxRotationSpeed.y = walk * arCurrentMaxSpeedsC.Speeds[5][1] + run * arCurrentMaxSpeedsC.Speeds[5][2];
        maxRotationSpeed.z = walk * arCurrentMaxSpeedsC.Speeds[6][1] + run * arCurrentMaxSpeedsC.Speeds[6][2];
    } else {
        maxRotationSpeed.x = arCurrentMaxSpeedsC.Speeds[4][2];
        maxRotationSpeed.y = arCurrentMaxSpeedsC.Speeds[5][2];
        maxRotationSpeed.z = arCurrentMaxSpeedsC.Speeds[6][2];
    }
    return afAccelerationC / maxRotationSpeed.z;
}

float DenormalizeAngleAcceleration(float afCurrentSpeedC, float afAccelerationC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC) {
    float fretSpeed = arCurrentMaxSpeedsC.Speeds[2][1];
    float fminSpeed = arCurrentMaxSpeedsC.Speeds[2][2];
    float fmaxSpeed = 0.0f;
    if (afCurrentSpeedC <= fretSpeed) {
        fmaxSpeed = fretSpeed > 0.0f ? afCurrentSpeedC / fretSpeed : 0.0f;
    } else if (afCurrentSpeedC >= fminSpeed) {
        fmaxSpeed = fminSpeed > 0.0f ? afCurrentSpeedC / fminSpeed + 1.0f : 0.0f;
    } else {
        float fdeltaMaxMin = fminSpeed - fretSpeed;
        fmaxSpeed = fdeltaMaxMin > 0.0f ? (afCurrentSpeedC - fretSpeed) / fdeltaMaxMin + 1.0f : fretSpeed;
    }
    float speed = fmaxSpeed;
    NiPoint3 maxRotationSpeed;
    if (speed <= 1.0f) {
        maxRotationSpeed.x = arCurrentMaxSpeedsC.Speeds[4][1];
        maxRotationSpeed.y = arCurrentMaxSpeedsC.Speeds[5][1];
        maxRotationSpeed.z = arCurrentMaxSpeedsC.Speeds[6][1];
    } else if (speed <= 2.0f) {
        float walk = 2.0f - speed;
        float run = speed - 1.0f;
        maxRotationSpeed.x = walk * arCurrentMaxSpeedsC.Speeds[4][1] + run * arCurrentMaxSpeedsC.Speeds[4][2];
        maxRotationSpeed.y = walk * arCurrentMaxSpeedsC.Speeds[5][1] + run * arCurrentMaxSpeedsC.Speeds[5][2];
        maxRotationSpeed.z = walk * arCurrentMaxSpeedsC.Speeds[6][1] + run * arCurrentMaxSpeedsC.Speeds[6][2];
    } else {
        maxRotationSpeed.x = arCurrentMaxSpeedsC.Speeds[4][2];
        maxRotationSpeed.y = arCurrentMaxSpeedsC.Speeds[5][2];
        maxRotationSpeed.z = arCurrentMaxSpeedsC.Speeds[6][2];
    }
    return maxRotationSpeed.z * afAccelerationC;
}

float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float aCurrentRotationSpeedC, float aRotationAccelerationC, float aMaxRotationSpeedC,
    float aDistanceC, float aYawDifferenceC) {
    float currentRotationSpeed = 0.0f;
    float timeToTurn = fabsf(aYawDifferenceC);
    if (aRotationAccelerationC > 0.0f) {
        float angularDistanceToTravel = aCurrentRotationSpeedC;
        if (aCurrentRotationSpeedC * aYawDifferenceC < 0.0f) {
            float fdistanceToStop = fabsf(aCurrentRotationSpeedC);
            currentRotationSpeed = fabsf(-fdistanceToStop) / aRotationAccelerationC;
            timeToTurn += (fdistanceToStop + (0.0f - fdistanceToStop) * 0.5f) * currentRotationSpeed;
            angularDistanceToTravel = 0.0f;
        }
        angularDistanceToTravel = fabsf(angularDistanceToTravel);
        float distanceToReachFullSpeed = 1.0f / aRotationAccelerationC;
        float timeToReachFullSpeed = aMaxRotationSpeedC - angularDistanceToTravel;
        float fspeedDelta = fabsf(timeToReachFullSpeed) * distanceToReachFullSpeed;
        float d = (angularDistanceToTravel + timeToReachFullSpeed * 0.5f) * fspeedDelta;
        if (d > timeToTurn)
            currentRotationSpeed = (BSSqrt(aRotationAccelerationC * 2.0f * timeToTurn + angularDistanceToTravel * angularDistanceToTravel) - angularDistanceToTravel) * distanceToReachFullSpeed;
        else
            currentRotationSpeed += (timeToTurn - d) / aMaxRotationSpeedC + fspeedDelta;
    }
    if (currentRotationSpeed > 0.0f)
        return aDistanceC / currentRotationSpeed;
    return FLT_MAX;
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
