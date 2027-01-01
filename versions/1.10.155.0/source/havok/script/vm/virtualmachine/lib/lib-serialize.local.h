#pragma once

namespace hkbInternal { struct lua_State; }

namespace hkbInternal {

namespace hks {

class StringReader {
public:
    StringReader(hkbInternal::lua_State *);
    ~StringReader();
    static const char * Read(hkbInternal::lua_State *, void *, unsigned __int64 *);
    char * m_data;  // 0x0
    unsigned __int64 m_dataSize;  // 0x8
    unsigned __int64 m_size;  // 0x10
    hkbInternal::lua_State * m_state;  // 0x18
};

}  // namespace hks

}  // namespace hkbInternal
