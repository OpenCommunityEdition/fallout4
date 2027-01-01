#pragma once

namespace `anonymous-namespace' {

struct hkbCombineTransformsModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[9];  // 0x0
    float m_translationOut[4];  // 0x24
    float m_rotationOut[4];  // 0x34
    float m_leftTranslation[4];  // 0x44
    float m_leftRotation[4];  // 0x54
    float m_rightTranslation[4];  // 0x64
    float m_rightRotation[4];  // 0x74
};

}  // namespace `anonymous-namespace'
