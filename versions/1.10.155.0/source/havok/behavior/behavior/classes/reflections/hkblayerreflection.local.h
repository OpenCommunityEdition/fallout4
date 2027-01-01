#pragma once

namespace `anonymous-namespace' {

struct hkbLayer_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[10];  // 0x0
    float m_weight;  // 0x28
    int m_onEventId;  // 0x2c
    int m_offEventId;  // 0x30
    signed char m_useMotion;  // 0x34
};

}  // namespace `anonymous-namespace'
