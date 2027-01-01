#pragma once

namespace `anonymous-namespace' {

struct hkbFootIkModifierLeg_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[17];  // 0x0
    float m_originalAnkleTransformMS[12];  // 0x44
    float m_kneeAxisLS[4];  // 0x74
    float m_footEndLS[4];  // 0x84
    float m_footRaisedAnkleHeightMS;  // 0x94
    float m_maxAnkleHeightMS;  // 0x98
    float m_minAnkleHeightMS;  // 0x9c
    float m_maxKneeAngleDegrees;  // 0xa0
    short m_hipIndex;  // 0xa4
    short m_kneeIndex;  // 0xa6
    short m_ankleIndex;  // 0xa8
};

struct hkbFootIkModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[20];  // 0x0
    float m_raycastDistanceUp;  // 0x50
    float m_raycastDistanceDown;  // 0x54
    unsigned int m_collisionFilterInfo;  // 0x58
    float m_forwardAlignFraction;  // 0x5c
    float m_sidewaysSampleWidth;  // 0x60
    signed char m_keepSourceFootEndAboveGround;  // 0x64
    signed char m_alignMode;  // 0x65
};

}  // namespace `anonymous-namespace'
