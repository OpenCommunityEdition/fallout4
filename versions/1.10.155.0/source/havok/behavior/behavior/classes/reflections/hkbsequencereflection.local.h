#pragma once

namespace `anonymous-namespace' {

struct hkbSequence_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[15];  // 0x0
    int m_enableEventId;  // 0x3c
    int m_disableEventId;  // 0x40
};

}  // namespace `anonymous-namespace'
