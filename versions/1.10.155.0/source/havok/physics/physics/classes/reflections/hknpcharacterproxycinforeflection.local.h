#pragma once

namespace {

struct hknpCharacterProxyCinfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[22];
    float m_dynamicFriction;
    float m_keepContactTolerance;
    float m_keepDistance;
    float m_contactAngleSensitivity;
    unsigned int m_userPlanes;
    float m_maxCharacterSpeedForSolver;
    float m_characterStrength;
    float m_maxSlope;
    float m_penetrationRecoverySpeed;
    int m_maxCastIterations;
};

}  // namespace
