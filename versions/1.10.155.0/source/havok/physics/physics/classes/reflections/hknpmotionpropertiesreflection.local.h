#pragma once

namespace `anonymous-namespace' {

struct hknpMotionProperties_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[20];  // 0x0
    float m_gravityFactor;  // 0x50
    float m_timeFactor;  // 0x54
    float m_solverStabilizationSpeedThreshold;  // 0x58
};

}  // namespace `anonymous-namespace'
