#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSAudioListener {
public:
    virtual ~BSAudioListener();
    virtual void SetPosition(const NiPoint3 &) = 0;
    virtual void SetOrientation(const NiPoint3 &, const NiPoint3 &) = 0;
    BSAudioListener();
    const NiPoint3 & GetPosition() const;
    const NiPoint3 & GetFrontOrientation() const;
    const NiPoint3 & GetTopOrientation() const;
protected:
    NiPoint3 ListenerPosition;  // 0x8
    NiPoint3 FrontOrientation;  // 0x14
    NiPoint3 TopOrientation;  // 0x20
    NiPoint3 vVelocity;  // 0x2c
    unsigned __int64 uiTimeLastUpdated;  // 0x38
    float fVelocity;  // 0x40
};
