#pragma once

namespace `anonymous-namespace' {

struct BSLookAtModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[38];  // 0x0
    signed char m_HeadTrackingOn1;  // 0x98
    signed char m_HeadTrackingOn2;  // 0x99
    float m_onGain;  // 0x9c
    float m_offGain;  // 0xa0
    float m_onLeadIn;  // 0xa4
    float m_offLeadIn;  // 0xa8
    signed char m_useBoneGains;  // 0xac
    float m_refPoseBlendGain;  // 0xb0
    int m_restoreDefaultRefPosEventId;  // 0xb4
    float m_targetLocation[4];  // 0xb8
    int m_snapToTargetEventId;  // 0xc8
};

}  // namespace `anonymous-namespace'
