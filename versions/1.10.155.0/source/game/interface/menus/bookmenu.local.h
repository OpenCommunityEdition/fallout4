#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class NiMatrix3;

namespace {

class LocationRotationInterpolator {
public:
    enum LOCATION_INTERPOLATOR_TYPE {
        LIT_EASE_IN_EASE_OUT,
        LIT_EASE_OUT,
    };
    LocationRotationInterpolator();
    void StartInterpolation(const NiPoint3 &, const NiMatrix3 &, NiPoint3, const NiMatrix3 &, float, float, float, float,
                            LocationRotationInterpolator::LOCATION_INTERPOLATOR_TYPE, float);
    float GetPercent();
    void GetLocation(NiPoint3 &);
    void GetRotation(NiQuaternion &);
    float GetOffsetMult();
    float GetScale();
    bool GetFinished();
protected:
    NiPoint3 Locations[2];
    NiQuaternion Rotations[2];
    float fOffsetMult[2];
    float fScale[2];
    LocationRotationInterpolator::LOCATION_INTERPOLATOR_TYPE eType;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

}  // namespace
