#include "havok/behavior/behavior/generator/script/lua/hkbluabase.h"
#include "havok/script/vm/virtualmachine/state.h"

namespace hkbInternal { int luaL_checkinteger(lua_State *, int); }

int hkbLuaBase::int_check(hkbInternal::lua_State *apLua_State, int aiValue) {
    return hkbInternal::luaL_checkinteger(apLua_State, aiValue);
}

void hkbLuaBase::int_open(hkbInternal::lua_State *apLua_State) {}

void hkbLuaBase::hkReal_open(hkbInternal::lua_State *apLua_State) {}

bool hkbLuaBase::isLuaAvailable() {
    return true;
}

hkbLuaBase::LuaOptions::LuaOptions() : m_context(0), m_output(0), m_event(0), m_queryInterface(0), m_timestep(-1.0f), m_refId(-1), m_internalData(0) {}
