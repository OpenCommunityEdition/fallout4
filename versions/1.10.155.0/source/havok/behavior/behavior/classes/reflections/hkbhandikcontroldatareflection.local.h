#pragma once

namespace `anonymous-namespace' {

struct hkbHandIkControlData_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[12];  // 0x0
    float m_targetPosition[4];  // 0x30
    float m_targetRotation[4];  // 0x40
    float m_targetNormal[4];  // 0x50
    float m_transformOnFraction;  // 0x60
    float m_handleChangeSpeed;  // 0x64
    signed char m_handleChangeMode;  // 0x68
};

}  // namespace `anonymous-namespace'
