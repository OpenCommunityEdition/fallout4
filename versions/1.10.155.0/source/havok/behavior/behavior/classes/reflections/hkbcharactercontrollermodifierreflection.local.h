#pragma once

namespace `anonymous-namespace' {

struct hkbCharacterControllerModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[10];  // 0x0
    float m_initialVelocity[4];  // 0x28
    signed char m_motionMode;  // 0x38
    signed char m_forceDownwardMomentum;  // 0x39
    signed char m_applyGravity;  // 0x3a
    signed char m_isTouchingGround;  // 0x3b
};

struct hkbCharacterControllerModifierControlData_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[4];  // 0x0
    float m_verticalGain;  // 0x10
    float m_horizontalCatchUpGain;  // 0x14
};

}  // namespace `anonymous-namespace'
