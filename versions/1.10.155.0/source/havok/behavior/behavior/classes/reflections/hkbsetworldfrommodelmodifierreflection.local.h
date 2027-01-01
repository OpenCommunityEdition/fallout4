#pragma once

namespace `anonymous-namespace' {

struct hkbSetWorldFromModelModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[4];  // 0x0
    float m_translation[4];  // 0x10
    float m_rotation[4];  // 0x20
    signed char m_setTranslation;  // 0x30
    signed char m_setRotation;  // 0x31
};

}  // namespace `anonymous-namespace'
