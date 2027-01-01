#pragma once
#include "havok/common/base/types/hktrait.h"


class hkRadixSort {
public:
    struct SortData16 {
        HK_DECLARE_POD_TYPE();
        union {
            unsigned short m_key;
            unsigned char m_keys[2];
        };
        unsigned short m_userData;
    };
    struct SortData32 {
        HK_DECLARE_POD_TYPE();
        union {
            unsigned int m_key;
            unsigned char m_keys[4];
        };
        unsigned int m_userData;
    };
    struct SortData64 {
        HK_DECLARE_POD_TYPE();
        union {
            unsigned __int64 m_key;
            unsigned char m_keys[8];
        };
        unsigned int m_userData;
    };
    static void sort16(SortData16 *, int, SortData16 *);
    static void sort32(SortData32 *, int, SortData32 *);
    static void sort64(SortData64 *, int, SortData64 *);
};
