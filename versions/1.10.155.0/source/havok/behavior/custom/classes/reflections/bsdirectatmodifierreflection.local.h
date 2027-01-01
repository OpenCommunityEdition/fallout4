#pragma once

namespace `anonymous-namespace' {

struct BSDirectAtModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[45];  // 0x0
    signed char m_directAtOn;  // 0xb4
    short m_sourceBoneIndex;  // 0xb6
    signed char m_offsetsCharacterRelative;  // 0xb8
    short m_startBoneIndex;  // 0xba
    short m_endBoneIndex;  // 0xbc
    float m_limitHeadingDegreesCCW;  // 0xc0
    float m_limitHeadingDegreesCW;  // 0xc4
    float m_limitPitchDegreesUp;  // 0xc8
    float m_limitPitchDegreesDown;  // 0xcc
    float m_onGain;  // 0xd0
    float m_offGain;  // 0xd4
    float m_onLeadIn;  // 0xd8
    float m_offLeadIn;  // 0xdc
    signed char m_allowSourceBonePoseCapture;  // 0xe0
    float m_sourceBonePoseCaptureBlendGain;  // 0xe4
    int m_useCurrentSourceBonePoseEventId;  // 0xe8
    int m_snapToTargetEventId;  // 0xec
};

}  // namespace `anonymous-namespace'
