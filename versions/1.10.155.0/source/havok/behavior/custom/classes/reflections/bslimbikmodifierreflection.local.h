#pragma once

namespace `anonymous-namespace' {

struct BSLimbIKModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[9];  // 0x0
    float m_limitAngleDegrees;  // 0x24
    short m_startBoneIndex;  // 0x28
    short m_endBoneIndex;  // 0x2a
    float m_gain;  // 0x2c
    float m_boneRadius;  // 0x30
    float m_castOffset;  // 0x34
};

}  // namespace `anonymous-namespace'
