#pragma once
#include <stdlib.h>
#include <string.h>
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; class StringPinner; }}

namespace hkbInternal {

void hkss_stringCopy(char *, unsigned __int64, const char *);

namespace hks {

unsigned int stringHash(const char *, unsigned __int64);

class InternString : public hkbInternal::hks::GenericChunkHeader {
public:
    static hkbInternal::hks::InternString * getStringMemory(hkbInternal::lua_State *, unsigned __int64);
    unsigned __int64 getLength() const { return m_lengthbits & ~(STATIC_BIT_MASK | COMPILER_BIT_MASK); }
    int isStatic() const { return (m_lengthbits & STATIC_BIT_MASK) != 0; }
    int isCompilerTemp() const { return (m_lengthbits >> 62) & 1; }
    void setCompilerTemp() { m_lengthbits |= COMPILER_BIT_MASK; }
    void unSetCompilerTemp() { m_lengthbits &= ~COMPILER_BIT_MASK; }

    void init(const unsigned __int64 length, const unsigned int hash, const char * data) {
        init(length, hash);
        memcpy(m_data, data, length);
        m_data[length] = '\0';
    }

    void init(const unsigned __int64 length, const unsigned int hash) {
        m_lengthbits = length;
        m_hash = hash;
    }


    unsigned __int64 getAllocatedSize() const {
        return sizeof(GenericChunkHeader) + sizeof(m_lengthbits) + sizeof(m_hash) + getLength() + 7;
    }

    const char * getData() const { return m_data; }
    unsigned int getHash() const { return m_hash; }

    InternString(unsigned __int64 lengthbits, unsigned int hash, const char * const data) : m_lengthbits(lengthbits), m_hash(hash) {
        hkss_stringCopy(m_data, sizeof(m_data), data);
    }

    static const unsigned __int64 STATIC_BIT_MASK = 0x8000000000000000;
    static const unsigned __int64 COMPILER_BIT_MASK = 0x4000000000000000;
protected:
    unsigned __int64 m_lengthbits;  // 0x8
    unsigned int m_hash;  // 0x10
    char m_data[30];  // 0x14
};

class StringTable {
public:
    unsigned int removeItem(hkbInternal::lua_State *, const unsigned int);
    hkbInternal::hks::InternString * get(unsigned int hash) const { return m_data[hash & m_mask]; }
private:
    int naturalPosition(unsigned int) const;
    hkbInternal::hks::InternString * findItem(hkbInternal::lua_State *, const char *, const unsigned __int64, const unsigned int);
public:
    hkbInternal::hks::InternString * internHashed(hkbInternal::lua_State *, const char *, unsigned __int64, unsigned int);

    __forceinline hkbInternal::hks::InternString * intern(hkbInternal::lua_State * state, const char * string, unsigned __int64 length) {
        return internHashed(state, string, length, stringHash(string, length));
    }

    hkbInternal::hks::InternString * const_intern_inplace(hkbInternal::lua_State *, hkbInternal::hks::InternString *, unsigned __int64);
    hkbInternal::hks::InternString * intern_inplace(hkbInternal::lua_State *, hkbInternal::hks::InternString *, unsigned __int64);
    hkbInternal::hks::InternString * internPinned(hkbInternal::lua_State *, const char *, unsigned __int64);
    void init(hkbInternal::lua_State *, unsigned int);
    hkbInternal::hks::StringPinner * pushPinnedStack(hkbInternal::lua_State *);
    void popPinnedStack(hkbInternal::lua_State *);
    void shutdown(hkbInternal::lua_State *);
    unsigned __int64 profileDumpAllocations(hkbInternal::lua_State *) const;
    unsigned int getSize() const { return m_mask + 1; }
    unsigned int getCount() const { return m_count; }
private:
    int isEmptySlot(unsigned int) const;
    hkbInternal::hks::InternString * real_intern_inplace(hkbInternal::lua_State *, hkbInternal::hks::InternString *, const char *, unsigned __int64, unsigned int);
    void insert(hkbInternal::hks::InternString *, const unsigned int);
    void grow(hkbInternal::lua_State *);
    hkbInternal::hks::InternString ** m_data;  // 0x0
    unsigned int m_count;  // 0x8
    unsigned int m_mask;  // 0xc
public:
    hkbInternal::hks::StringPinner * m_pinnedStrings;  // 0x10
};

__forceinline unsigned int lookup3Rotate(unsigned int value, int bits) { return (value << bits) | (value >> (32 - bits)); }

__forceinline void lookup3Mix(unsigned int & a, unsigned int & b, unsigned int & c) {
    a -= c; a ^= lookup3Rotate(c, 4); c += b;
    b -= a; b ^= lookup3Rotate(a, 6); a += c;
    c -= b; c ^= lookup3Rotate(b, 8); b += a;
    a -= c; a ^= lookup3Rotate(c, 16); c += b;
    b -= a; b ^= lookup3Rotate(a, 19); a += c;
    c -= b; c ^= lookup3Rotate(b, 4); b += a;
}

__forceinline void lookup3Final(unsigned int & a, unsigned int & b, unsigned int & c) {
    c ^= b; c -= lookup3Rotate(b, 14);
    a ^= c; a -= lookup3Rotate(c, 11);
    b ^= a; b -= lookup3Rotate(a, 25);
    c ^= b; c -= lookup3Rotate(b, 16);
    a ^= c; a -= lookup3Rotate(c, 4);
    b ^= a; b -= lookup3Rotate(a, 14);
    c ^= b; c -= lookup3Rotate(b, 24);
}

// Only the first 31 characters of a string count.
__forceinline unsigned int stringHash(const char * string, unsigned __int64 length) {
    unsigned int a, b, c;
    a = b = c = 0x6b6f7265 + static_cast<unsigned int>(length);
    unsigned __int64 left = length < 31 ? length : 31;
    if (left > 12) {
        a += reinterpret_cast<const unsigned int *>(string)[0];
        b += reinterpret_cast<const unsigned int *>(string)[1];
        c += reinterpret_cast<const unsigned int *>(string)[2];
        lookup3Mix(a, b, c);
        left -= 12;
        string += 12;
    }
    if (left > 12) {
        a += reinterpret_cast<const unsigned int *>(string)[0];
        b += reinterpret_cast<const unsigned int *>(string)[1];
        c += reinterpret_cast<const unsigned int *>(string)[2];
        lookup3Mix(a, b, c);
        left -= 12;
        string += 12;
    }

    const unsigned char * k8 = reinterpret_cast<const unsigned char *>(string);
    const unsigned int * k = reinterpret_cast<const unsigned int *>(string);
    switch (left) {
    case 12: c += k[2]; b += k[1]; a += k[0]; break;
    case 11: c += static_cast<unsigned int>(k8[10]) << 8;
    case 10: c += static_cast<unsigned int>(k8[9]) << 16;
    case 9: c += static_cast<unsigned int>(k8[8]) << 24;
    case 8: b += k[1]; a += k[0]; break;
    case 7: b += static_cast<unsigned int>(k8[6]) << 8;
    case 6: b += static_cast<unsigned int>(k8[5]) << 16;
    case 5: b += static_cast<unsigned int>(k8[4]) << 24;
    case 4: a += k[0]; break;
    case 3: a += static_cast<unsigned int>(k8[2]) << 8;
    case 2: a += static_cast<unsigned int>(k8[1]) << 16;
    case 1: a += static_cast<unsigned int>(k8[0]) << 24; break;
    case 0: return c;
    }
    lookup3Final(a, b, c);
    return c;
}

}  // namespace hks

}  // namespace hkbInternal
