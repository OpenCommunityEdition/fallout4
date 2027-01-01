#pragma once

namespace `anonymous-namespace' {

struct hkbRotateCharacterModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[4];  // 0x0
    float m_degreesPerSecond;  // 0x10
    float m_speedMultiplier;  // 0x14
    float m_axisOfRotation[4];  // 0x18
};

}  // namespace `anonymous-namespace'
