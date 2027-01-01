#pragma once

namespace `anonymous-namespace' {

struct hkbGetWorldFromModelModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[2];  // 0x0
    float m_translationOut[4];  // 0x8
    float m_rotationOut[4];  // 0x18
};

}  // namespace `anonymous-namespace'
