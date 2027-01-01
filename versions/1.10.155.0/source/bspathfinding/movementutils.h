#pragma once
#include "bscore/bscoremath.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace Movement { struct MaxSpeeds; }

namespace MovementUtils {

void ComputeRotationFromEulerAngles(float afPitch, float afRoll, float afHeading, NiMatrix3 &arOutRotation);

inline void ComputeRotationFromEulerAngles(const NiPoint3 &arEuler, NiMatrix3 &arOutRotation) {
    ComputeRotationFromEulerAngles(arEuler.z, arEuler.x, arEuler.y, arOutRotation);
}

inline void WrapEulerAngleVector(NiPoint3A &arAngleVector) {
    BSWrap(arAngleVector.x, -NI_PI, NI_PI);
    BSWrap(arAngleVector.y, -NI_PI, NI_PI);
    BSWrap(arAngleVector.z, -NI_PI, NI_PI);
}

inline void ClampEulerAngleVector(const NiPoint3 &arAngleVector, const NiPoint3 &arLimits, NiPoint3 &arRetClampedAngleVector) {
    arRetClampedAngleVector.x = BSLimit(arAngleVector.x, -arLimits.x, arLimits.x);
    arRetClampedAngleVector.y = BSLimit(arAngleVector.y, -arLimits.y, arLimits.y);
    arRetClampedAngleVector.z = BSLimit(arAngleVector.z, -arLimits.z, arLimits.z);
}

}  // namespace MovementUtils
