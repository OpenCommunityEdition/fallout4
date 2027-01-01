#pragma once

namespace `anonymous-namespace' {

struct hknpCharacterProxyCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[22];  // 0x0
    float m_dynamicFriction;  // 0x58
    float m_keepContactTolerance;  // 0x5c
    float m_keepDistance;  // 0x60
    float m_contactAngleSensitivity;  // 0x64
    unsigned int m_userPlanes;  // 0x68
    float m_maxCharacterSpeedForSolver;  // 0x6c
    float m_characterStrength;  // 0x70
    float m_maxSlope;  // 0x74
    float m_penetrationRecoverySpeed;  // 0x78
    int m_maxCastIterations;  // 0x7c
};

}  // namespace `anonymous-namespace'
