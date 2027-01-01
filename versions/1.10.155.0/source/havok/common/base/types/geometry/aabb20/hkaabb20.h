#pragma once

class hkClass;
struct hkAabb24_16_24;
struct hkInternalClassMember;

struct hkAabb24_16_24 {
    union Coords {
        union {
            unsigned __int64 m_u64;  // 0x0
            struct {
                unsigned int m_lyzzz;
                unsigned int m_xxxhy;
            } m_comp;
            unsigned char m_u8[8];  // 0x0
        };
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    void setEmpty();
    void set(const hkAabb24_16_24 &);
    bool isEqual(const hkAabb24_16_24 &) const;
    bool isValid() const;
    unsigned __int64 disjoint(const hkAabb24_16_24 &) const;
    static unsigned __int64 yzDisjoint(const hkAabb24_16_24 &, const hkAabb24_16_24 &);
    bool contains(const hkAabb24_16_24 &) const;
    bool containsDontTouch(const hkAabb24_16_24 &) const;
    unsigned __int64 disjoint_usingUint64(const hkAabb24_16_24 &) const;
    unsigned int disjoint_usingSimd2(const hkAabb24_16_24 &) const;
    unsigned int disjoint_usingSimd4(const hkAabb24_16_24 &) const;
    static const hkInternalClassMember Members[0];
    hkAabb24_16_24::Coords m_min;  // 0x0
    hkAabb24_16_24::Coords m_max;  // 0x8
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24 {
    void getKey(unsigned int &) const;
    void getKey(unsigned short &) const;
    void setEndMarker();
    bool isEmpty() const;
    bool isEndMarker() const;
    unsigned int getMinXSortKey() const;
    unsigned int getMaxXSortKey() const;
    unsigned int m_key;  // 0x10
};
