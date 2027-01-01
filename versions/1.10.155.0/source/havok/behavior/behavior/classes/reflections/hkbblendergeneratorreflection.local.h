#pragma once

namespace `anonymous-namespace' {

struct hkbBlenderGenerator_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[16];  // 0x0
    float m_maxCyclicBlendParameter;  // 0x40
    short m_indexOfSyncMasterChild;  // 0x44
};

}  // namespace `anonymous-namespace'
