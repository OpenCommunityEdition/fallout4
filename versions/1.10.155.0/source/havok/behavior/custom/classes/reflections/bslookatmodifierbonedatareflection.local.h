#pragma once

namespace `anonymous-namespace' {

struct BSLookAtModifierBoneData_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[36];  // 0x0
    short m_index;  // 0x90
    float m_fwdAxisLS[4];  // 0x94
    float m_upAxisLS[4];  // 0xa4
    float m_limitAngleDegrees;  // 0xb4
    float m_limitAngleDegreesLeft;  // 0xb8
    float m_limitAngleDegreesRight;  // 0xbc
    float m_limitAngleDegreesUp;  // 0xc0
    float m_limitAngleDegreesDown;  // 0xc4
    float m_onGain;  // 0xc8
    float m_offGain;  // 0xcc
    float m_onLeadIn;  // 0xd0
    float m_offLeadIn;  // 0xd4
    signed char m_rotateAboutAxes;  // 0xd8
    signed char m_enabled;  // 0xd9
};

}  // namespace `anonymous-namespace'
