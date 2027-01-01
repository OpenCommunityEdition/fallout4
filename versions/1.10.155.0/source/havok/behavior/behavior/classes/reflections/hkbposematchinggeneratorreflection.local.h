#pragma once

namespace `anonymous-namespace' {

struct hkbPoseMatchingGenerator_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[18];  // 0x0
    float m_worldFromModelRotation[4];  // 0x48
    float m_blendSpeed;  // 0x58
    float m_minSpeedToSwitch;  // 0x5c
    float m_minSwitchTimeNoError;  // 0x60
    int m_startPlayingEventId;  // 0x64
    int m_startMatchingEventId;  // 0x68
    short m_rootBoneIndex;  // 0x6c
    short m_otherBoneIndex;  // 0x6e
    short m_anotherBoneIndex;  // 0x70
    short m_pelvisIndex;  // 0x72
    signed char m_mode;  // 0x74
};

}  // namespace `anonymous-namespace'
