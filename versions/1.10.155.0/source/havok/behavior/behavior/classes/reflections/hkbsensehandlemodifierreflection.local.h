#pragma once

namespace `anonymous-namespace' {

struct hkbSenseHandleModifierRange_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[4];  // 0x0
    float m_maxDistance;  // 0x10
};

struct hkbSenseHandleModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[19];  // 0x0
    float m_sensorLocalOffset[4];  // 0x4c
    float m_maxDistance;  // 0x5c
    short m_sensorRagdollBoneIndex;  // 0x60
    short m_sensorAnimationBoneIndex;  // 0x62
    signed char m_sensingMode;  // 0x64
};

}  // namespace `anonymous-namespace'
