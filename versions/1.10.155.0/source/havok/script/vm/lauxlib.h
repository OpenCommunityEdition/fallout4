#pragma once
#include "havok/script/vm/lua.h"

#define LUA_NOREF (-2)
#define LUA_REFNIL (-1)

namespace hkbInternal {

struct luaL_Reg {
    const char * name;  // 0x0
    lua_CFunction f;  // 0x8
};

struct luaL_Buffer {
    char * p;  // 0x0
    int lvl;  // 0x8
    lua_State * L;  // 0x10
    char buffer[512];  // 0x18
};

void luaL_addchar(luaL_Buffer * buffer, char c);
void luaL_addlstring(luaL_Buffer * buffer, const char * string, unsigned __int64 length);
void luaL_addsize(luaL_Buffer * buffer, unsigned __int64 size);
void luaL_addstring(luaL_Buffer * buffer, const char * string);
void luaL_addvalue(luaL_Buffer * buffer);
void luaL_buffinit(lua_State * state, luaL_Buffer * buffer);
void luaL_pushresult(luaL_Buffer * buffer);
char * luaL_prepbuffer(luaL_Buffer * buffer);

void luaL_argcheck(lua_State * state, int condition, int narg, const char * message);
int luaL_argerror(lua_State * state, int narg, const char * message);
int luaL_callmeta(lua_State * state, int index, const char * event);
void luaL_checkany(lua_State * state, int narg);
int luaL_checkinteger(lua_State * state, int narg);
const char * luaL_checklstring(lua_State * state, int narg, unsigned __int64 * length);
float luaL_checknumber(lua_State * state, int narg);
int luaL_checkoption(lua_State * state, int narg, const char * def, const char * const * const list);
void luaL_checkstack(lua_State * state, int size, const char * message);
void luaL_checktype(lua_State * state, int narg, int type);
void * luaL_checkudata(lua_State * state, int narg, const char * name);
int luaL_error(lua_State * state, const char * format, ...);
int luaL_getmetafield(lua_State * state, int index, const char * event);
void luaL_getmetatable(lua_State * state, const char * name);
const char * luaL_gsub(lua_State * state, const char * string, const char * pattern, const char * replacement);
int luaL_loadfile(lua_State * state, const char * fileName);
int luaL_loadbuffer(lua_State * state, const char * buffer, unsigned __int64 size, const char * name);
int luaL_loadstring(lua_State * state, const char * string);
int luaL_newmetatable(lua_State * state, const char * name);
lua_State * luaL_newstate();
int luaL_optinteger(lua_State * state, int narg, int def);
const char * luaL_optlstring(lua_State * state, int narg, const char * def, unsigned __int64 * length);
float luaL_optnumber(lua_State * state, int narg, float def);
int luaL_ref(lua_State * state, int index);
void luaL_unref(lua_State * state, int index, int ref);
void luaI_openlib(lua_State * state, const char * libraryName, const luaL_Reg * functions, int numUpvalues);
void luaL_register(lua_State * state, const char * libraryName, const luaL_Reg * functions);
const char * luaL_typename(lua_State * state, int index);
int luaL_typerror(lua_State * state, int narg, const char * typeName);
void luaL_where(lua_State * state, int level);
const char * luaL_findtable(lua_State * state, int index, const char * name, int sizeHint);

}  // namespace hkbInternal
