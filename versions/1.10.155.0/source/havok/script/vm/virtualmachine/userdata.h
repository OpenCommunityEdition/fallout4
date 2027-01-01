#pragma once
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { struct HashTable; struct Metatable; struct UserData; }}

namespace hkbInternal {

namespace hks {

struct UserData : public hkbInternal::hks::ChunkHeader {
    unsigned __int64 getAllocatedSize() const { return getSize(); }
    unsigned __int64 getPayloadSize() const { return getAllocatedSize() - (sizeof(UserData) - sizeof(m_data)); }
    void * getData() { return m_data; }
    static hkbInternal::hks::UserData * Create(hkbInternal::lua_State *, unsigned __int64);
    hkbInternal::hks::HashTable * m_env;  // 0x10
    hkbInternal::hks::Metatable * m_meta;  // 0x18
private:
    char m_data[8];  // 0x20
};

}  // namespace hks

}  // namespace hkbInternal
