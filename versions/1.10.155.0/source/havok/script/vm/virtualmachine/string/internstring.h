#pragma once
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class InternString; class StringPinner; }}

namespace hkbInternal {

namespace hks {

class InternString : public hkbInternal::hks::GenericChunkHeader {
public:
    static hkbInternal::hks::InternString * getStringMemory(hkbInternal::lua_State *, unsigned __int64);
    unsigned __int64 getLength() const;
    int isStatic() const;
    int isCompilerTemp() const;
    void setCompilerTemp();
    void unSetCompilerTemp();
    void init(const unsigned __int64, const unsigned int, const char *);
    void init(const unsigned __int64, const unsigned int);
    unsigned __int64 getAllocatedSize() const;
    const char * getData() const;
    unsigned int getHash() const;
    InternString(unsigned __int64, unsigned int, const char *);
    static const unsigned __int64 STATIC_BIT_MASK;
    static const unsigned __int64 COMPILER_BIT_MASK;
protected:
    unsigned __int64 m_lengthbits;  // 0x8
    unsigned int m_hash;  // 0x10
    char m_data[30];  // 0x14
};

class StringTable {
public:
    unsigned int removeItem(hkbInternal::lua_State *, const unsigned int);
    hkbInternal::hks::InternString * get(unsigned int) const;
private:
    int naturalPosition(unsigned int) const;
    hkbInternal::hks::InternString * findItem(hkbInternal::lua_State *, const char *, const unsigned __int64, const unsigned int);
public:
    hkbInternal::hks::InternString * internHashed(hkbInternal::lua_State *, const char *, unsigned __int64, unsigned int);
    hkbInternal::hks::InternString * intern(hkbInternal::lua_State *, const char *, unsigned __int64);
    hkbInternal::hks::InternString * const_intern_inplace(hkbInternal::lua_State *, hkbInternal::hks::InternString *, unsigned __int64);
    hkbInternal::hks::InternString * intern_inplace(hkbInternal::lua_State *, hkbInternal::hks::InternString *, unsigned __int64);
    hkbInternal::hks::InternString * internPinned(hkbInternal::lua_State *, const char *, unsigned __int64);
    void init(hkbInternal::lua_State *, unsigned int);
    hkbInternal::hks::StringPinner * pushPinnedStack(hkbInternal::lua_State *);
    void popPinnedStack(hkbInternal::lua_State *);
    void shutdown(hkbInternal::lua_State *);
    unsigned __int64 profileDumpAllocations(hkbInternal::lua_State *) const;
    unsigned int getSize() const;
    unsigned int getCount() const;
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

}  // namespace hks

}  // namespace hkbInternal
