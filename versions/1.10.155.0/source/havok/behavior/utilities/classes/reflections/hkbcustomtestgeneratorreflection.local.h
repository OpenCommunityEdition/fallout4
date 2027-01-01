#pragma once

namespace `anonymous-namespace' {

struct hkbCustomTestGeneratorSimpleTypes_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[29];  // 0x0
    signed char m_simpleTypeHkInt8Default;  // 0x74
    short m_simpleTypeHkInt16Default;  // 0x76
    int m_simpleTypeHkInt32Default;  // 0x78
    unsigned char m_simpleTypeHkUint8Default;  // 0x7c
    unsigned short m_simpleTypeHkUint16Default;  // 0x7e
    unsigned int m_simpleTypeHkUint32Default;  // 0x80
    float m_simpleTypeHkRealDefault;  // 0x84
};

}  // namespace `anonymous-namespace'
