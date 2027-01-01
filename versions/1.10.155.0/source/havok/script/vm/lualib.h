#pragma once
#include "havok/script/vm/lua.h"

namespace hkbInternal {

int luaopen_base(lua_State * state);
int luaopen_coroutine(lua_State * state);
int luaopen_debug(lua_State * state);
int luaopen_hks(lua_State * state);
int luaopen_io(lua_State * state);
int luaopen_math(lua_State * state);
int luaopen_os(lua_State * state);
int luaopen_package(lua_State * state);
int luaopen_profile(lua_State * state);
int luaopen_serialize(lua_State * state);
int luaopen_string(lua_State * state);
int luaopen_struct(lua_State * state);
int luaopen_table(lua_State * state);

void luaL_openlibs(lua_State * state);

}  // namespace hkbInternal
