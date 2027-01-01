#pragma once

namespace `anonymous-namespace' {

struct hkbBlendingTransitionEffect_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[19];  // 0x0
    unsigned short m_flags;  // 0x4c
    signed char m_endMode;  // 0x4e
    signed char m_blendCurve;  // 0x4f
    short m_alignmentBone;  // 0x50
};

}  // namespace `anonymous-namespace'
