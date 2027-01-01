#pragma once

namespace {

struct hknpCharacterRigidBodyCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[18];
    float m_mass;
    float m_weldingTolerance;
    unsigned char m_additionMode;
    unsigned char m_additionFlags;
    float m_maxSlope;
    float m_maxForce;
    float m_maxSpeedForSimplexSolver;
    float m_supportDistance;
};

}  // namespace
