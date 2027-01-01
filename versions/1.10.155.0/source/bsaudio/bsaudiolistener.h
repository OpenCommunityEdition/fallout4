#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
    virtual void SetPosition(const NiPoint3 &) = 0;
    virtual void SetOrientation(const NiPoint3 &, const NiPoint3 &) = 0;
    BSAudioListener() :
        ListenerPosition(NiPoint3::ZERO),
        FrontOrientation(NiPoint3::UNIT_X),
        TopOrientation(NiPoint3::UNIT_Z),
        vVelocity(NiPoint3::ZERO),
        uiTimeLastUpdated(0),
        fVelocity(0.0f) {
    }
    const NiPoint3 & GetPosition() const { return ListenerPosition; }
    const NiPoint3 & GetFrontOrientation() const { return FrontOrientation; }
    const NiPoint3 & GetTopOrientation() const { return TopOrientation; }
protected:
    NiPoint3 ListenerPosition;  // 0x8
    NiPoint3 FrontOrientation;  // 0x14
    NiPoint3 TopOrientation;  // 0x20
    NiPoint3 vVelocity;  // 0x2c
    unsigned __int64 uiTimeLastUpdated;  // 0x38
    float fVelocity;  // 0x40
};
