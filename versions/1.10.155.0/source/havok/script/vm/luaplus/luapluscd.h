#pragma once
#include "havok/script/vm/luaplus/luaplustypewrapper.h"
#include "havok/script/vm/virtualmachine/lua_impl.inl"

namespace hkbInternal {

namespace LPCD {

struct LuaLightUserData {
    LuaLightUserData(const void *);
    const void * m_value;  // 0x0
};

struct LuaUserData {
    LuaUserData(const void *);
    const void * m_value;  // 0x0
};

struct LuaNil {
};

inline void Push(lua_State * state, bool value) { lua_pushboolean(state, value); }
inline void Push(lua_State * state, int value) { lua_pushinteger(state, value); }
inline void Push(lua_State * state, float value) { lua_pushnumber(state, value); }
inline void Push(lua_State * state, const char * value) { lua_pushstring(state, value); }
inline void Push(lua_State * state, const LuaNil &) { lua_pushnil(state); }
inline void Push(lua_State * state, const void * value) { lua_pushlightuserdata(state, const_cast<void *>(value)); }

inline void Get(TypeWrapper<void>, lua_State *, int) {}

template <class T>
struct ReturnSpecialization {
    // TODO Call: DEPENDENT Call(T (*)(), hkbInternal::lua_State *, DEPENDENT)
};

}  // namespace LPCD

}  // namespace hkbInternal
