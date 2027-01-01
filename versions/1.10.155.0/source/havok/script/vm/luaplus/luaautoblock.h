#pragma once

namespace hkbInternal { struct lua_State; }
namespace hkbInternal { namespace LuaPlus { class LuaAutoBlock; class LuaPluaApiStackCheck; class LuaState; }}

namespace hkbInternal {

namespace LuaPlus {

class LuaAutoBlock {
public:
    LuaAutoBlock(hkbInternal::LuaPlus::LuaState *);
    LuaAutoBlock(hkbInternal::lua_State *);
    ~LuaAutoBlock();
private:
    hkbInternal::LuaPlus::LuaAutoBlock & operator=(const hkbInternal::LuaPlus::LuaAutoBlock &);
    hkbInternal::lua_State * m_state;  // 0x0
    const int m_top;  // 0x8
};

class LuaPluaApiStackCheck {
    hkbInternal::LuaPlus::LuaPluaApiStackCheck operator=(const hkbInternal::LuaPlus::LuaPluaApiStackCheck &);
public:
    LuaPluaApiStackCheck(hkbInternal::lua_State *);
    ~LuaPluaApiStackCheck() {}
private:
    hkbInternal::lua_State * m_state;  // 0x0
    const int m_top;  // 0x8
};

}  // namespace LuaPlus

}  // namespace hkbInternal
