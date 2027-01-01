#pragma once

namespace `anonymous-namespace' {

struct hkbAiControlControlDataBlendable_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[2];  // 0x0
    float m_desiredSpeed;  // 0x8
    float m_maximumSpeed;  // 0xc
};

struct hkbAiControlControlDataNonBlendable_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[2];  // 0x0
    signed char m_canControl;  // 0x8
};

}  // namespace `anonymous-namespace'
