#pragma once
#include "havok/script/vm/lualib.h"
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luastackobject.h"
#include "havok/script/vm/luaplus/luastate.h"
#include "havok/script/vm/virtualmachine/lua_impl.inl"

namespace hkbInternal {

namespace LuaPlus {

inline void LuaState::OpenLibs() { luaL_openlibs(GetCState()); }

inline LuaStackObject LuaState::StackTop() { return LuaStackObject(this, GetTop()); }
inline int LuaState::GetTop() const { return lua_gettop(GetCState()); }

inline void LuaState::Pop(int count) { lua_pop(GetCState(), count); }

inline LuaStackObject LuaState::CreateTable(int numArray, int numHash) {
    lua_createtable(GetCState(), numArray, numHash);
    return LuaStackObject(this, GetTop());
}

inline LuaObject LuaState::GetGlobals() { return LuaStackObject(this, LUA_GLOBALSINDEX); }
inline LuaObject LuaState::GetGlobal(const char * name) { return GetGlobals()[name]; }

}  // namespace LuaPlus

}  // namespace hkbInternal
