#pragma once
#include "havok/script/vm/virtualmachine/memory/memorychunk.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace hks { class UpValue; }}

namespace hkbInternal {

namespace hks {

class UpValue : public hkbInternal::hks::ChunkHeader {
public:
    void close(hkbInternal::lua_State *);
    hkbInternal::HksObject m_storage;  // 0x10
    hkbInternal::HksObject * loc;  // 0x20
    hkbInternal::hks::UpValue * m_next;  // 0x28
};

}  // namespace hks

}  // namespace hkbInternal
