#pragma once

namespace `anonymous-namespace' {

struct hkbGetHandleOnBoneModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[4];  // 0x0
    short m_ragdollBoneIndex;  // 0x10
    short m_animationBoneIndex;  // 0x12
};

}  // namespace `anonymous-namespace'
