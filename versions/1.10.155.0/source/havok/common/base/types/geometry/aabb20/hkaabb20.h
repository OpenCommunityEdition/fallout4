#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
struct hkInternalClassMember;

struct __declspec(align(16)) hkAabb24_16_24 {
    union Coords {
        union {
            unsigned __int64 m_u64;
            struct {
                unsigned int m_lyzzz;
                unsigned int m_xxxhy;
            } m_comp;
            unsigned char m_u8[8];
        };
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkAabb24_16_24);
    static const hkClass &staticClass();
    void setEmpty();
    void set(const hkAabb24_16_24 &);
    bool isEqual(const hkAabb24_16_24 &) const;
    bool isValid() const;
    unsigned __int64 disjoint(const hkAabb24_16_24 &) const;
    static unsigned __int64 yzDisjoint(const hkAabb24_16_24 &a, const hkAabb24_16_24 &b);
    bool contains(const hkAabb24_16_24 &) const;
    bool containsDontTouch(const hkAabb24_16_24 &) const;
    unsigned __int64 disjoint_usingUint64(const hkAabb24_16_24 &) const;
    unsigned int disjoint_usingSimd2(const hkAabb24_16_24 &) const;
    unsigned int disjoint_usingSimd4(const hkAabb24_16_24 &) const;
    static const hkInternalClassMember Members[];
    Coords m_min;
    Coords m_max;
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24 {
    void getKey(unsigned int &key) const { key = m_key; }
    void getKey(unsigned short &key) const { key = static_cast<unsigned short>(m_key); }
    void setEndMarker();
    bool isEmpty() const;
    bool isEndMarker() const;
    unsigned int getMinXSortKey() const;
    unsigned int getMaxXSortKey() const;
    unsigned int m_key;
};

#include "havok/common/base/types/geometry/aabb20/hkaabb20.inl"
