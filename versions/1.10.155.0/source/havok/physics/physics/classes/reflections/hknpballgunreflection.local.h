#pragma once

namespace `anonymous-namespace' {

struct hknpBallGun_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[11];  // 0x0
    float m_bulletRadius;  // 0x2c
    float m_bulletVelocity;  // 0x30
    float m_bulletMass;  // 0x34
    float m_damageMultiplier;  // 0x38
    int m_maxBulletsInWorld;  // 0x3c
    float m_bulletOffsetFromCenter[4];  // 0x40
};

}  // namespace `anonymous-namespace'
