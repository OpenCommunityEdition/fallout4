#pragma once

namespace `anonymous-namespace' {

struct hkbLookAtModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[20];  // 0x0
    float m_targetWS[4];  // 0x50
    float m_headForwardLS[4];  // 0x60
    float m_neckForwardLS[4];  // 0x70
    float m_neckRightLS[4];  // 0x80
    float m_eyePositionHS[4];  // 0x90
    float m_newTargetGain;  // 0xa0
    float m_onGain;  // 0xa4
    float m_offGain;  // 0xa8
    float m_limitAngleDegrees;  // 0xac
    float m_limitAngleLeft;  // 0xb0
    float m_limitAngleRight;  // 0xb4
    float m_limitAngleUp;  // 0xb8
    float m_limitAngleDown;  // 0xbc
    short m_headIndex;  // 0xc0
    short m_neckIndex;  // 0xc2
    signed char m_isOn;  // 0xc4
};

}  // namespace `anonymous-namespace'
