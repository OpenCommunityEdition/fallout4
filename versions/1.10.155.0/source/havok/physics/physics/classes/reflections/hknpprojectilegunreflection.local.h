#pragma once

namespace `anonymous-namespace' {

struct hknpProjectileGun_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[5];  // 0x0
    int m_maxProjectiles;  // 0x14
    float m_reloadTime;  // 0x18
};

}  // namespace `anonymous-namespace'
