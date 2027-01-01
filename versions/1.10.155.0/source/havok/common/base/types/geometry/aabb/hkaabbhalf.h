#pragma once

class hkAabb;
class hkClass;
struct hkInternalClassMember;

struct hkAabbHalf {
    union data {
        union {
            unsigned short u16[8];  // 0x0
            unsigned int u32[4];  // 0x0
        };
    };
    static const hkClass & staticClass();
    void pack(const hkAabb &);
    void unpackUnaligned(hkAabb &) const;
    void unpackAligned(hkAabb &) const;
    static const hkInternalClassMember Members[0];
    static const unsigned int cstRoundingU[4];
    static const unsigned int cstRoundingD[4];
    unsigned short m_data[8];  // 0x0
};
