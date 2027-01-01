#pragma once

namespace hkbInternal { struct lua_State; }

namespace hkbInternal {

namespace hks {

class MemoryBuffer {
public:
    MemoryBuffer(hkbInternal::lua_State *);
    ~MemoryBuffer();
    static int Write(hkbInternal::lua_State *, const void *, unsigned __int64, void *);
    int write(hkbInternal::lua_State *, const void *, unsigned __int64);
    void grow();
    void push(hkbInternal::lua_State *) const;
    char * m_data;  // 0x0
    unsigned __int64 m_size;  // 0x8
    unsigned __int64 m_curr;  // 0x10
    hkbInternal::lua_State * m_state;  // 0x18
};

}  // namespace hks

}  // namespace hkbInternal
