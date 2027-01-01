#pragma once

namespace `anonymous-namespace' {

struct hkbFootIkDriverInfoLeg_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[14];  // 0x0
    float m_kneeAxisLS[4];  // 0x38
    float m_footEndLS[4];  // 0x48
    float m_footRaisedAnkleHeightMS;  // 0x58
    float m_maxAnkleHeightMS;  // 0x5c
    float m_minAnkleHeightMS;  // 0x60
    float m_maxKneeAngleDegrees;  // 0x64
    float m_maxAnkleAngleDegrees;  // 0x68
    short m_hipIndex;  // 0x6c
    short m_hipSiblingIndex;  // 0x6e
    short m_kneeIndex;  // 0x70
    short m_kneeSiblingIndex;  // 0x72
    short m_ankleIndex;  // 0x74
};

struct hkbFootIkDriverInfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[13];  // 0x0
    float m_raycastDistanceUp;  // 0x34
    float m_raycastDistanceDown;  // 0x38
    unsigned int m_collisionFilterInfo;  // 0x3c
    float m_forwardAlignFraction;  // 0x40
    float m_sidewaysAlignFraction;  // 0x44
    signed char m_keepSourceFootEndAboveGround;  // 0x48
};

}  // namespace `anonymous-namespace'
