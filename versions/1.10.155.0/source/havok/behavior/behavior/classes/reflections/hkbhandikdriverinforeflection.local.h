#pragma once

namespace `anonymous-namespace' {

struct hkbHandIkDriverInfoHand_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[14];  // 0x0
    float m_elbowAxisLS[4];  // 0x38
    float m_backHandNormalLS[4];  // 0x48
    float m_handOffsetLS[4];  // 0x58
    float m_handOrienationOffsetLS[4];  // 0x68
    float m_maxElbowAngleDegrees;  // 0x78
    short m_shoulderIndex;  // 0x7c
    short m_shoulderSiblingIndex;  // 0x7e
    short m_elbowIndex;  // 0x80
    short m_elbowSiblingIndex;  // 0x82
    short m_wristIndex;  // 0x84
    signed char m_enforceEndPosition;  // 0x86
};

struct hkbHandIkDriverInfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[2];  // 0x0
    signed char m_fadeInOutCurve;  // 0x8
};

}  // namespace `anonymous-namespace'
