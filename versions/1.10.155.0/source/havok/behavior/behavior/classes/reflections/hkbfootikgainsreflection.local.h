#pragma once

namespace `anonymous-namespace' {

struct hkbFootIkGains_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[12];  // 0x0
    float m_onOffGain;  // 0x30
    float m_groundAscendingGain;  // 0x34
    float m_groundDescendingGain;  // 0x38
    float m_footPlantedGain;  // 0x3c
    float m_footRaisedGain;  // 0x40
    float m_footLockingGain;  // 0x44
    float m_errorUpDownBias;  // 0x48
    float m_ankleOrientationGain;  // 0x4c
};

}  // namespace `anonymous-namespace'
