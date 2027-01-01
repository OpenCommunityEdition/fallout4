#pragma once

namespace `anonymous-namespace' {

struct hknpMotionCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[11];  // 0x0
    signed char m_enableDeactivation;  // 0x2c
    float m_inverseMass;  // 0x30
    float m_massFactor;  // 0x34
    float m_maxLinearAccelerationDistancePerStep;  // 0x38
    float m_maxRotationToPreventTunneling;  // 0x3c
    float m_centerOfMassWorld[4];  // 0x40
    float m_orientation[4];  // 0x50
    float m_linearVelocity[4];  // 0x60
    float m_angularVelocity[4];  // 0x70
};

}  // namespace `anonymous-namespace'
