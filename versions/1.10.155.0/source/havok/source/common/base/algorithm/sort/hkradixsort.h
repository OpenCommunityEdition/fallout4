#pragma once

namespace hkTrait { template <int T> struct TraitBool; }

class hkRadixSort {
public:
    struct SortData16 {
        char operator==(const hkTrait::TraitBool<1> &) const;
        union {
            unsigned short m_key;  // 0x0
            unsigned char m_keys[2];  // 0x0
        };
        unsigned short m_userData;  // 0x2
    };
    struct SortData32 {
        char operator==(const hkTrait::TraitBool<1> &) const;
        union {
            unsigned int m_key;  // 0x0
            unsigned char m_keys[4];  // 0x0
        };
        unsigned int m_userData;  // 0x4
    };
    struct SortData64 {
        char operator==(const hkTrait::TraitBool<1> &) const;
        union {
            unsigned __int64 m_key;  // 0x0
            unsigned char m_keys[8];  // 0x0
        };
        unsigned int m_userData;  // 0x8
    };
    static void sort16(hkRadixSort::SortData16 *, int, hkRadixSort::SortData16 *);
    static void sort32(hkRadixSort::SortData32 *, int, hkRadixSort::SortData32 *);
    static void sort64(hkRadixSort::SortData64 *, int, hkRadixSort::SortData64 *);
};
