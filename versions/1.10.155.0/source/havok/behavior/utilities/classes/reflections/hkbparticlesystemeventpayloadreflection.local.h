#pragma once

namespace `anonymous-namespace' {

struct hkbParticleSystemEventPayload_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[6];  // 0x0
    unsigned char m_type;  // 0x18
    short m_emitBoneIndex;  // 0x1a
    float m_offset[4];  // 0x1c
    float m_direction[4];  // 0x2c
    int m_numParticles;  // 0x3c
    float m_speed;  // 0x40
};

}  // namespace `anonymous-namespace'
