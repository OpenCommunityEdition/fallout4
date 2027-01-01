#pragma once

namespace `anonymous-namespace' {

struct hkbGetUpModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[9];  // 0x0
    float m_groundNormal[4];  // 0x24
    float m_duration;  // 0x34
    short m_rootBoneIndex;  // 0x38
    short m_otherBoneIndex;  // 0x3a
    short m_anotherBoneIndex;  // 0x3c
};

}  // namespace `anonymous-namespace'
