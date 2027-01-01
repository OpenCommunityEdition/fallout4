#pragma once

namespace `anonymous-namespace' {

struct hkbTransitionEffect_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[6];  // 0x0
    signed char m_selfTransitionMode;  // 0x18
    signed char m_eventMode;  // 0x19
};

}  // namespace `anonymous-namespace'
