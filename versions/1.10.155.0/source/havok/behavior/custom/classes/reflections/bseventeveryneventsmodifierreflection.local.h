#pragma once

namespace `anonymous-namespace' {

struct BSEventEveryNEventsModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[7];  // 0x0
    signed char m_numberOfEventsBeforeSend;  // 0x1c
    signed char m_minimumNumberOfEventsBeforeSend;  // 0x1d
};

}  // namespace `anonymous-namespace'
