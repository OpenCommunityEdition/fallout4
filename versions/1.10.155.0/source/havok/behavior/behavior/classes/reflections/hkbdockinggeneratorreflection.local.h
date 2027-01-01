#pragma once

namespace `anonymous-namespace' {

struct hkbDockingGenerator_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[12];  // 0x0
    short m_dockingBone;  // 0x30
    unsigned short m_flags;  // 0x32
    int m_intervalStart;  // 0x34
    int m_intervalEnd;  // 0x38
};

}  // namespace `anonymous-namespace'
