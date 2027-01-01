#pragma once

namespace `anonymous-namespace' {

struct hkbEvaluateHandleModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[12];  // 0x0
    float m_handlePositionOut[4];  // 0x30
    float m_handleRotationOut[4];  // 0x40
    float m_handleChangeSpeed;  // 0x50
    signed char m_handleChangeMode;  // 0x54
};

}  // namespace `anonymous-namespace'
