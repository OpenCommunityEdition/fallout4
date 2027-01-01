#pragma once

namespace `anonymous-namespace' {

struct BSAlignBoneModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[14];  // 0x0
    short m_boneIndex;  // 0x38
    signed char m_rotation;  // 0x3a
    signed char m_translation;  // 0x3b
    short m_weaponBoneIndex;  // 0x3c
    short m_weaponMirroredBoneIndex;  // 0x3e
    float m_debugTargetLocation[4];  // 0x40
    float m_debugTargetRotation[4];  // 0x50
};

}  // namespace `anonymous-namespace'
