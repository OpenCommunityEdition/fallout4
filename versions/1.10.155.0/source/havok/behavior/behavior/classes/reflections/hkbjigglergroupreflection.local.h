#pragma once

namespace `anonymous-namespace' {

struct hkbJigglerGroup_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[10];  // 0x0
    float m_mass;  // 0x28
    float m_stiffness;  // 0x2c
    float m_damping;  // 0x30
    float m_maxElongation;  // 0x34
    float m_maxCompression;  // 0x38
    signed char m_propagateToChildren;  // 0x3c
};

}  // namespace `anonymous-namespace'
