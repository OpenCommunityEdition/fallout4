#pragma once

namespace `anonymous-namespace' {

struct hkbFootIkControlsModifierLeg_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[6];  // 0x0
    signed char m_enabled;  // 0x18
};

struct hkbFootIkControlsModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[4];  // 0x0
    float m_errorOutTranslation[4];  // 0x10
    float m_alignWithGroundRotation[4];  // 0x20
};

}  // namespace `anonymous-namespace'
