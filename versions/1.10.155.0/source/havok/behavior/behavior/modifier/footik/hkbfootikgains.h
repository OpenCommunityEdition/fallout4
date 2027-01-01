#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkbFootIkGains {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbFootIkGains);
    static const hkClass & staticClass();
    hkbFootIkGains(hkFinishLoadedObjectFlag flag) {}

    hkbFootIkGains()
        : m_onOffGain(0.2f), m_groundAscendingGain(1.0f), m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f), m_footRaisedGain(1.0f),
          m_footLockingGain(1.0f), m_worldFromModelFeedbackGain(0.0f), m_errorUpDownBias(1.0f), m_alignWorldFromModelGain(0.0f),
          m_hipOrientationGain(0.0f), m_maxKneeAngleDifference(0.0f), m_ankleOrientationGain(0.5f) {}

    static const hkInternalClassMember Members[0];
    float m_onOffGain;  // 0x0
    float m_groundAscendingGain;  // 0x4
    float m_groundDescendingGain;  // 0x8
    float m_footPlantedGain;  // 0xc
    float m_footRaisedGain;  // 0x10
    float m_footLockingGain;  // 0x14
    float m_worldFromModelFeedbackGain;  // 0x18
    float m_errorUpDownBias;  // 0x1c
    float m_alignWorldFromModelGain;  // 0x20
    float m_hipOrientationGain;  // 0x24
    float m_maxKneeAngleDifference;  // 0x28
    float m_ankleOrientationGain;  // 0x2c
};
