#pragma once
#include "havok/script/vm/virtualmachine/lua_impl.inl"

namespace hkbInternal { struct lua_State; }

namespace hkbInternal {

namespace hks {

class MemoryBuffer {
public:
    MemoryBuffer(hkbInternal::lua_State *);
    ~MemoryBuffer();
    static int Write(hkbInternal::lua_State * state, const void * data, unsigned __int64 size, void * buffer) {
        return static_cast<MemoryBuffer *>(buffer)->write(state, data, size);
    }

    int write(hkbInternal::lua_State *, const void * data, unsigned __int64 size) {
        const char * source = static_cast<const char *>(data);
        for (unsigned __int64 i = 0; i < size; ++i) {
            if (m_curr == m_size)
                grow();
            m_data[m_curr] = source[i];
            ++m_curr;
        }
        return 0;
    }

    void grow();
    void push(hkbInternal::lua_State * state) const { hksi_lua_pushlstring(state, m_data, m_curr); }
    char * m_data;  // 0x0
    unsigned __int64 m_size;  // 0x8
    unsigned __int64 m_curr;  // 0x10
    hkbInternal::lua_State * m_state;  // 0x18
};

}  // namespace hks

}  // namespace hkbInternal
