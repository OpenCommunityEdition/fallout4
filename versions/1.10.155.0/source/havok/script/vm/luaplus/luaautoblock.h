#pragma once
#include "havok/script/vm/virtualmachine/lua_impl.inl"

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaAutoBlock; class LuaPluaApiStackCheck; class LuaState; }}

namespace hkbInternal {

namespace LuaPlus {

class LuaAutoBlock {
public:
    LuaAutoBlock(hkbInternal::LuaPlus::LuaState *);
    LuaAutoBlock(hkbInternal::lua_State * state) : m_state(state), m_top(lua_gettop(state)) {}
    ~LuaAutoBlock() { lua_settop(m_state, m_top); }
private:
    hkbInternal::LuaPlus::LuaAutoBlock & operator=(const hkbInternal::LuaPlus::LuaAutoBlock &);
    hkbInternal::lua_State * m_state;  // 0x0
    const int m_top;  // 0x8
};

class LuaPluaApiStackCheck {
    hkbInternal::LuaPlus::LuaPluaApiStackCheck operator=(const hkbInternal::LuaPlus::LuaPluaApiStackCheck &);
public:
    LuaPluaApiStackCheck(hkbInternal::lua_State * state) : m_state(state), m_top(lua_gettop(state)) {}
    ~LuaPluaApiStackCheck() {}
private:
    hkbInternal::lua_State * m_state;  // 0x0
    const int m_top;  // 0x8
};

}  // namespace LuaPlus

}  // namespace hkbInternal
