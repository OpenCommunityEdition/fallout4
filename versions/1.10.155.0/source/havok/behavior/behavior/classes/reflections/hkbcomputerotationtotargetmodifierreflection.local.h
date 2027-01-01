#pragma once

namespace `anonymous-namespace' {

struct hkbComputeRotationToTargetModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[7];  // 0x0
    float m_rotationOut[4];  // 0x1c
    float m_targetPosition[4];  // 0x2c
    float m_currentPosition[4];  // 0x3c
    float m_currentRotation[4];  // 0x4c
    float m_localAxisOfRotation[4];  // 0x5c
    float m_localFacingDirection[4];  // 0x6c
};

}  // namespace `anonymous-namespace'
