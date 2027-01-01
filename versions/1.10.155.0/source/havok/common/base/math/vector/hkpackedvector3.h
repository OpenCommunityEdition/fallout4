#pragma once

class hkClass;
class hkVector4d;
class hkVector4f;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

struct hkPackedVector3 {
    union s2u {
        union {
            short i16[4];  // 0x0
            unsigned int u32[2];  // 0x0
        };
    };
    static const hkClass & staticClass();
    void pack(const hkVector4d &);
    void pack(const hkVector4f &);
    void _pack(const hkVector4d &);
    void _pack(const hkVector4f &);
    void unpack(hkVector4d &) const;
    void unpack(hkVector4f &) const;
    void unpackAligned16(hkVector4d &) const;
    void unpackAligned16(hkVector4f &) const;
    static const hkInternalClassMember Members[0];
    short m_values[4];  // 0x0
};

struct hkPackedVector8_3 {
    union s2u {
        union {
            signed char i8[4];  // 0x0
            unsigned int u32;  // 0x0
        };
    };
    static const hkClass & staticClass();
    char operator==(const hkTrait::TraitBool<1> &) const;
    void pack(const hkVector4d &);
    void pack(const hkVector4f &);
    void _pack(const hkVector4d &);
    void _pack(const hkVector4f &);
    void unpack(hkVector4d &) const;
    void unpack(hkVector4f &) const;
    void setZero();
    static const hkInternalClassMember Members[0];
    union {
        signed char m_u8[4];
        unsigned int m_u32;
    } m_values;
};
