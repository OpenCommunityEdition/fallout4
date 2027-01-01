#pragma once

namespace `anonymous-namespace' {

struct BSTweenerModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[9];  // 0x0
    signed char m_tweenPosition;  // 0x24
    signed char m_tweenRotation;  // 0x25
    float m_targetPosition[4];  // 0x28
    float m_targetRotation[4];  // 0x38
};

}  // namespace `anonymous-namespace'
