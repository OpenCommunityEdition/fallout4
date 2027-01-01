#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class NiMatrix3;

namespace `anonymous-namespace' {

class LocationRotationInterpolator {
public:
    enum LOCATION_INTERPOLATOR_TYPE {
        LIT_EASE_IN_EASE_OUT,
        LIT_EASE_OUT,
    };
    LocationRotationInterpolator();
    void StartInterpolation(const NiPoint3 &, const NiMatrix3 &, NiPoint3, const NiMatrix3 &, float, float, float, float, `anonymous-namespace'::LocationRotationInterpolator::LOCATION_INTERPOLATOR_TYPE, float);
    float GetPercent();
    void GetLocation(NiPoint3 &);
    void GetRotation(NiQuaternion &);
    float GetOffsetMult();
    float GetScale();
    bool GetFinished();
protected:
    NiPoint3 Locations[2];  // 0x0
    NiQuaternion Rotations[2];  // 0x18
    float fOffsetMult[2];  // 0x38
    float fScale[2];  // 0x40
    `anonymous-namespace'::LocationRotationInterpolator::LOCATION_INTERPOLATOR_TYPE eType;  // 0x48
    float fDuration;  // 0x4c
    float fStartTime;  // 0x50
    bool bFinished;  // 0x54
};

}  // namespace `anonymous-namespace'
