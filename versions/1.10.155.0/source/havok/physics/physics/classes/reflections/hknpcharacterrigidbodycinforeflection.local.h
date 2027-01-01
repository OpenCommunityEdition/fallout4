#pragma once

namespace `anonymous-namespace' {

struct hknpCharacterRigidBodyCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[18];  // 0x0
    float m_mass;  // 0x48
    float m_weldingTolerance;  // 0x4c
    unsigned char m_additionMode;  // 0x50
    unsigned char m_additionFlags;  // 0x51
    float m_maxSlope;  // 0x54
    float m_maxForce;  // 0x58
    float m_maxSpeedForSimplexSolver;  // 0x5c
    float m_supportDistance;  // 0x60
};

}  // namespace `anonymous-namespace'
