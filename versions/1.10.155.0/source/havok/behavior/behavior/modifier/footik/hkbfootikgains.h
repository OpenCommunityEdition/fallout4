#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkbFootIkGains {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbFootIkGains(hkFinishLoadedObjectFlag);
    hkbFootIkGains();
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
