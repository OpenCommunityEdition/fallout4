#pragma once

namespace `anonymous-namespace' {

struct hkbDampingModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[13];  // 0x0
    float m_kP;  // 0x34
    float m_kI;  // 0x38
    float m_kD;  // 0x3c
    signed char m_enableScalarDamping;  // 0x40
    float m_rawVector[4];  // 0x44
    float m_dampedVector[4];  // 0x54
    float m_vecErrorSum[4];  // 0x64
    float m_vecPreviousError[4];  // 0x74
};

}  // namespace `anonymous-namespace'
