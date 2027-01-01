#pragma once

namespace `anonymous-namespace' {

struct hkbDetectCloseToGroundModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[7];  // 0x0
    float m_closeToGroundHeight;  // 0x1c
    float m_raycastDistanceDown;  // 0x20
    unsigned int m_collisionFilterInfo;  // 0x24
    short m_boneIndex;  // 0x28
    short m_animBoneIndex;  // 0x2a
};

}  // namespace `anonymous-namespace'
