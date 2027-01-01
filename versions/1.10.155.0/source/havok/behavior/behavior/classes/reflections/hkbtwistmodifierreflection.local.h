#pragma once

namespace `anonymous-namespace' {

struct hkbTwistModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[9];  // 0x0
    float m_axisOfRotation[4];  // 0x24
    short m_startBoneIndex;  // 0x34
    short m_endBoneIndex;  // 0x36
    signed char m_rotationAxisCoordinates;  // 0x38
    signed char m_isAdditive;  // 0x39
};

}  // namespace `anonymous-namespace'
