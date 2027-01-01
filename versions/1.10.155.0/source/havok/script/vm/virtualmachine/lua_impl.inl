#pragma once
#include "havok/script/vm/lua.h"
#include "havok/script/vm/virtualmachine/hksobject.inl"
#include "havok/script/vm/virtualmachine/kernel/closure.h"

// The functions of lua.h. Each is there twice: hksi_lua_* is what the virtual machine itself calls.

namespace hkbInternal {

int hksi_lua_error(lua_State *);
void hksi_lua_settable(lua_State *, int);

namespace hks {

// The object at a place that is not on the stack.
__forceinline HksObject * pseudoIndexToHksObject(lua_State * state, int index) {
    if (index == LUA_REGISTRYINDEX)
        return &state->m_global->m_registry;
    if (index == LUA_GLOBALSINDEX)
        return &state->globals;
    if (index == LUA_ENVIRONINDEX) {
        state->m_cEnv.v.table = state->m_apistack.base[-1].v.cClosure->m_env;
        state->m_cEnv.t = TTABLE;
        return &state->m_cEnv;
    }
    return &state->m_apistack.base[-1].v.cClosure->m_upvalues[LUA_GLOBALSINDEX - 1 - index];
}

__forceinline HksObject * indexToHksObjectSafe(lua_State * state, int index, int & none) {
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0) {
            HksObject * object = state->m_apistack.base - 1 + index;
            if (object < state->m_apistack.top) {
                none = 0;
                return object;
            } else {
                none = 1;
                return 0;
            }
        }
        if (index < 0) {
            HksObject * object = state->m_apistack.top + index;
            if (object >= state->m_apistack.base) {
                none = 0;
                return object;
            } else {
                none = 1;
                return 0;
            }
        }
        none = 1;
        return 0;
    }
    none = 0;
    return pseudoIndexToHksObject(state, index);
}

__forceinline HksObject * indexToHksObjectFast(lua_State * state, int index) {
    if (index > LUA_REGISTRYINDEX) {
        if (index > 0)
            return state->m_apistack.base - 1 + index;
        return state->m_apistack.top + index;
    }
    return pseudoIndexToHksObject(state, index);
}

}  // namespace hks

inline int hksi_lua_type(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return LUA_TNONE;
    return hks_obj_type(object);
}

inline int lua_type(lua_State * state, int index) { return hksi_lua_type(state, index); }

inline int hksi_lua_isboolean(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isboolean(object);
}

inline int lua_isboolean(lua_State * state, int index) { return hksi_lua_isboolean(state, index); }

inline int hksi_lua_isnil(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isnil(object);
}

inline int lua_isnil(lua_State * state, int index) { return hksi_lua_isnil(state, index); }

inline int hksi_lua_isnumber(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isnumber(state, object);
}

inline int lua_isnumber(lua_State * state, int index) { return hksi_lua_isnumber(state, index); }

inline int hksi_lua_iscfunction(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_iscfunction(object);
}

inline int lua_iscfunction(lua_State * state, int index) { return hksi_lua_iscfunction(state, index); }

inline int hksi_lua_isifunction(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isifunction(object);
}

inline int lua_isifunction(lua_State * state, int index) { return hksi_lua_isifunction(state, index); }

inline int hksi_lua_isfunction(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isfunction(object);
}

inline int lua_isfunction(lua_State * state, int index) { return hksi_lua_isfunction(state, index); }

inline int hksi_lua_isstring(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isstring(object);
}

inline int lua_isstring(lua_State * state, int index) { return hksi_lua_isstring(state, index); }

inline int hksi_lua_istable(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_istable(object);
}

inline int lua_istable(lua_State * state, int index) { return hksi_lua_istable(state, index); }

inline int hksi_hks_isstruct(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isstruct(object);
}

inline int hks_isstruct(lua_State * state, int index) { return hksi_hks_isstruct(state, index); }

inline int hksi_lua_isthread(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isthread(object);
}

inline int lua_isthread(lua_State * state, int index) { return hksi_lua_isthread(state, index); }

inline int hksi_lua_isuserdata(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_isuserdata(object);
}

inline int lua_isuserdata(lua_State * state, int index) { return hksi_lua_isuserdata(state, index); }

inline int hksi_lua_isnone(lua_State * state, int index) {
    int none;
    hks::indexToHksObjectSafe(state, index, none);
    return none;
}

inline int lua_isnone(lua_State * state, int index) { return hksi_lua_isnone(state, index); }

inline void hksi_lua_pushboolean(lua_State * state, int value) {
    HksObject * top = state->m_apistack.top;
    hks_obj_newboolean(value, top);
    state->m_apistack.top = top + 1;
}

inline void lua_pushboolean(lua_State * state, int value) { hksi_lua_pushboolean(state, value); }

inline void hksi_lua_pushnil(lua_State * state) {
    HksObject * top = state->m_apistack.top;
    hks_obj_newnil(top);
    state->m_apistack.top = top + 1;
}

inline void lua_pushnil(lua_State * state) { hksi_lua_pushnil(state); }

inline void hksi_lua_pushnumber(lua_State * state, float value) {
    HksObject * top = state->m_apistack.top;
    hks_obj_newnumber(value, top);
    state->m_apistack.top = top + 1;
}

inline void lua_pushnumber(lua_State * state, float value) { hksi_lua_pushnumber(state, value); }

inline void hksi_lua_pushinteger(lua_State * state, int value) {
    HksObject * top = state->m_apistack.top;
    hks_obj_newinteger(value, top);
    state->m_apistack.top = top + 1;
}

inline void lua_pushinteger(lua_State * state, int value) { hksi_lua_pushinteger(state, value); }

inline void hksi_lua_pushlightuserdata(lua_State * state, void * value) {
    HksObject * top = state->m_apistack.top;
    hks_obj_newlightuserdata(value, top);
    state->m_apistack.top = top + 1;
}

inline void lua_pushlightuserdata(lua_State * state, void * value) { hksi_lua_pushlightuserdata(state, value); }

__forceinline void hksi_lua_pushlstring_forceinlined(lua_State * state, const char * string, unsigned __int64 length) {
    hks::S_API_STACK_PUSH_KR(state, hks_obj_newlstringhashed(state, string, length, hks::stringHash(string, length)));
}

inline void lua_pushlstring_forceinlined(lua_State * state, const char * string, unsigned __int64 length) { hksi_lua_pushlstring_forceinlined(state, string, length); }

inline void hksi_lua_pushlstring(lua_State * state, const char * string, unsigned __int64 length) {
    hksi_lua_pushlstring_forceinlined(state, string, length);
}

inline void lua_pushlstring(lua_State * state, const char * string, unsigned __int64 length) { hksi_lua_pushlstring(state, string, length); }

inline void hksi_lua_pushstring(lua_State * state, const char * string) {
    if (!string)
        hksi_lua_pushnil(state);
    else
        hksi_lua_pushlstring(state, string, strlen(string));
}

inline void lua_pushstring(lua_State * state, const char * string) { hksi_lua_pushstring(state, string); }

inline int hksi_lua_pushthread(lua_State * state) {
    HksObject * object = state->m_apistack.top;
    object->v.thread = state;
    object->t = TTHREAD;
    const int isMain = hks::stateIsMain(state);
    state->m_apistack.top = object + 1;
    return isMain;
}

inline int lua_pushthread(lua_State * state) { return hksi_lua_pushthread(state); }

inline int hksi_lua_toboolean(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_toboolean(object);
}

inline int lua_toboolean(lua_State * state, int index) { return hksi_lua_toboolean(state, index); }

inline float hksi_lua_tonumber(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0.0f;
    return hks_obj_tonumber(state, object);
}

inline float lua_tonumber(lua_State * state, int index) { return hksi_lua_tonumber(state, index); }

inline int hksi_lua_tointeger(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_tointeger(state, object);
}

inline int lua_tointeger(lua_State * state, int index) { return hksi_lua_tointeger(state, index); }

inline void * hksi_lua_touserdata(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_touserdata(object);
}

inline void * lua_touserdata(lua_State * state, int index) { return hksi_lua_touserdata(state, index); }

inline const char * hksi_lua_tolstring(lua_State * state, int index, unsigned __int64 * length) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_tolstring(state, object, length);
}

inline const char * lua_tolstring(lua_State * state, int index, unsigned __int64 * length) { return hksi_lua_tolstring(state, index, length); }

inline const char * hksi_lua_tostring(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_tolstring(state, object, 0);
}

inline const char * lua_tostring(lua_State * state, int index) { return hksi_lua_tostring(state, index); }

inline const void * hksi_lua_topointer(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_topointer(object);
}

inline const void * lua_topointer(lua_State * state, int index) { return hksi_lua_topointer(state, index); }

inline lua_State * hksi_lua_tothread(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_tothread(object);
}

inline lua_State * lua_tothread(lua_State * state, int index) { return hksi_lua_tothread(state, index); }

inline int hksi_lua_gettop(lua_State * state) {
    return hks::S_API_STACK_FRAMESIZE(state);
}

inline int lua_gettop(lua_State * state) { return hksi_lua_gettop(state); }

inline void hksi_lua_settop(lua_State * state, int index) {
    if (index >= 0) {
        HksObject * top = state->m_apistack.top;
        HksObject * newTop = state->m_apistack.base + index;
        while (top < newTop) {
            hks_obj_newnil(top);
            ++top;
        }
        state->m_apistack.top = newTop;
    } else {
        state->m_apistack.top += index + 1;
    }
}

inline void lua_settop(lua_State * state, int index) { hksi_lua_settop(state, index); }

inline void hksi_lua_pop(lua_State * state, int count) {
    state->m_apistack.top -= count;
}

inline void lua_pop(lua_State * state, int count) { hksi_lua_pop(state, count); }

inline void hksi_lua_pushvalue(lua_State * state, int index) {
    hks::S_API_STACK_PUSH(state, *hks::indexToHksObjectFast(state, index));
}

inline void lua_pushvalue(lua_State * state, int index) { hksi_lua_pushvalue(state, index); }

inline void hksi_lua_remove(lua_State * state, int index) {
    HksObject * top = state->m_apistack.top;
    if (index > 0)
        index -= static_cast<int>(top - state->m_apistack.base), --index;
    for (__int64 i = index; i < 0; ++i)
        top[i] = top[i + 1];
    state->m_apistack.top = top - 1;
}

inline void lua_remove(lua_State * state, int index) { hksi_lua_remove(state, index); }

inline void hksi_lua_insert(lua_State * state, int index) {
    HksObject * top = state->m_apistack.top;
    const __int64 count = index > 0 ? static_cast<int>(top - state->m_apistack.base) - index + 1 : -index;
    const HksObject object = top[-1];
    HksObject * place = top - 1;
    for (__int64 i = 1; i < count; ++i) {
        --place;
        place[1] = place[0];
    }
    top[-count] = object;
    state->m_apistack.top = top;
}

inline void lua_insert(lua_State * state, int index) { hksi_lua_insert(state, index); }

inline void hksi_lua_replace(lua_State * state, int index) {
    if (index == LUA_ENVIRONINDEX && state->m_callStack.getLevel() < 0) {
        hksi_lua_pushstring(state, "no calling environment");
        hksi_lua_error(state);
    }
    HksObject * object = hks::indexToHksObjectFast(state, index);
    HksObject * source = state->m_apistack.top - 1;
    *object = *source;
    if (index <= LUA_REGISTRYINDEX) {
        if (index == LUA_REGISTRYINDEX) {
            hks_obj_gc_write_barrier(state, state->m_global->m_root, source);
        } else if (index == LUA_GLOBALSINDEX) {
            hks_obj_gc_write_barrier(state, state, source);
        } else if (index == LUA_ENVIRONINDEX) {
            hks::cclosure * function = state->m_apistack.base[-1].v.cClosure;
            function->m_env = source->v.table;
            hks_obj_gc_write_barrier(state, function, source);
        } else {
            hks_obj_gc_write_barrier(state, state->m_apistack.base[-1].v.cClosure, source);
        }
    }
    state->m_apistack.top = source;
}

inline void lua_replace(lua_State * state, int index) { hksi_lua_replace(state, index); }

inline int hksi_lua_lessthan(lua_State * state, int index1, int index2) {
    int none1, none2;
    HksObject * object1 = hks::indexToHksObjectSafe(state, index1, none1);
    HksObject * object2 = hks::indexToHksObjectSafe(state, index2, none2);
    if (none1 || none2)
        return 0;
    return hks_obj_lessthan(state, object1, object2);
}

inline int lua_lessthan(lua_State * state, int index1, int index2) { return hksi_lua_lessthan(state, index1, index2); }

inline int hksi_lua_equal(lua_State * state, int index1, int index2) {
    int none1, none2;
    HksObject * object1 = hks::indexToHksObjectSafe(state, index1, none1);
    HksObject * object2 = hks::indexToHksObjectSafe(state, index2, none2);
    if (none1 || none2)
        return 0;
    return hks_obj_equal(state, object1, object2);
}

inline int lua_equal(lua_State * state, int index1, int index2) { return hksi_lua_equal(state, index1, index2); }

inline int hksi_lua_rawequal(lua_State * state, int index1, int index2) {
    int none1, none2;
    HksObject * object1 = hks::indexToHksObjectSafe(state, index1, none1);
    HksObject * object2 = hks::indexToHksObjectSafe(state, index2, none2);
    if (none1 || none2)
        return 0;
    return hks_obj_rawequal(state, object1, object2);
}

inline int lua_rawequal(lua_State * state, int index1, int index2) { return hksi_lua_rawequal(state, index1, index2); }

inline void hksi_lua_getfenv(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none) {
        hksi_lua_pushnil(state);
    } else {
        HksObject * top = state->m_apistack.top;
        hks_obj_getfenv(state, object, top);
        state->m_apistack.top = top + 1;
    }
}

inline void lua_getfenv(lua_State * state, int index) { hksi_lua_getfenv(state, index); }

inline int hksi_lua_setfenv(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    int result = none ? 0 : hks_obj_setfenv(state, object, state->m_apistack.top - 1);
    --state->m_apistack.top;
    return result;
}

inline int lua_setfenv(lua_State * state, int index) { return hksi_lua_setfenv(state, index); }

inline void hksi_lua_getfield(lua_State * state, int index, const char * name) {
    const HksObject table = *hks::indexToHksObjectFast(state, index);
    hksi_lua_pushstring(state, name);
    const HksObject value = hks_obj_getfield(state, table, state->m_apistack.top[-1]);
    --state->m_apistack.top;
    hks::S_API_STACK_PUSH(state, value);
}

inline void lua_getfield(lua_State * state, int index, const char * name) { hksi_lua_getfield(state, index, name); }

inline int hksi_lua_checkstack(lua_State * state, int count) {
    if (count > 0 && hks::stateCheckStack(state, count))
        state->m_callStack.growApiStack(state, count);
    return 1;
}

inline int lua_checkstack(lua_State * state, int count) { return hksi_lua_checkstack(state, count); }

inline void hksi_lua_setfield(lua_State * state, int index, const char * name) {
    hksi_lua_checkstack(state, 2);
    hksi_lua_pushstring(state, name);
    hksi_lua_insert(state, -2);
    hksi_lua_settable(state, index - (index < 0 && index > LUA_REGISTRYINDEX));
}

inline void lua_setfield(lua_State * state, int index, const char * name) { hksi_lua_setfield(state, index, name); }

inline void hksi_lua_getglobal(lua_State * state, const char * name) {
    const HksObject table = state->globals;
    hksi_lua_pushstring(state, name);
    const HksObject value = hks_obj_getfield(state, table, state->m_apistack.top[-1]);
    --state->m_apistack.top;
    hks::S_API_STACK_PUSH(state, value);
}

inline void lua_getglobal(lua_State * state, const char * name) { hksi_lua_getglobal(state, name); }

inline int hksi_lua_getmetatable(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    HksObject * top = state->m_apistack.top;
    if (hks_obj_getmetatable(state, object, top)) {
        state->m_apistack.top = top + 1;
        return 1;
    }
    return 0;
}

inline int lua_getmetatable(lua_State * state, int index) { return hksi_lua_getmetatable(state, index); }

inline int hksi_lua_setmetatable(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 1;
    hks_obj_setmetatable(state, object, state->m_apistack.top - 1);
    --state->m_apistack.top;
    return 1;
}

inline int lua_setmetatable(lua_State * state, int index) { return hksi_lua_setmetatable(state, index); }

inline void hksi_lua_gettable(lua_State * state, int index) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    const HksObject value = hks_obj_gettable(state, *object, state->m_apistack.top - 1);
    state->m_apistack.top[-1] = MakeObject(value);
}

inline void lua_gettable(lua_State * state, int index) { hksi_lua_gettable(state, index); }

inline void hksi_lua_settable(lua_State * state, int index) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    HksObject * top = state->m_apistack.top;
    hks_obj_settable(state, object, top - 2, top - 1);
    state->m_apistack.top -= 2;
}

inline void lua_settable(lua_State * state, int index) { hksi_lua_settable(state, index); }

inline void hksi_lua_rawget(lua_State * state, int index) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    hks_obj_rawget(state, object, state->m_apistack.top - 1, state->m_apistack.top - 1);
}

inline void lua_rawget(lua_State * state, int index) { hksi_lua_rawget(state, index); }

inline void hksi_lua_rawgeti(lua_State * state, int index, int n) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    HksObject * top = state->m_apistack.top;
    hks_obj_rawgeti(state, object, n, top);
    state->m_apistack.top = top + 1;
}

inline void lua_rawgeti(lua_State * state, int index, int n) { hksi_lua_rawgeti(state, index, n); }

inline void hksi_lua_rawset(lua_State * state, int index) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    HksObject * top = state->m_apistack.top;
    hks_obj_rawset(state, object, top - 2, top - 1);
    state->m_apistack.top -= 2;
}

inline void lua_rawset(lua_State * state, int index) { hksi_lua_rawset(state, index); }

inline void hksi_lua_rawseti(lua_State * state, int index, int n) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    hks_obj_rawseti(state, object, n, state->m_apistack.top - 1);
    --state->m_apistack.top;
}

inline void lua_rawseti(lua_State * state, int index, int n) { hksi_lua_rawseti(state, index, n); }

inline void * hksi_lua_rawget_array_lud(lua_State * state, int index, int n) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    const HksObject value = hks_obj_rawget_array(state, object, n);
    return RegType(value) == TLIGHTUSERDATA ? RegPointer(value) : 0;
}

inline void hksi_lua_rawset_array_lud(lua_State * state, int index, int n, void * value) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    HksObject valueObject;
    hks_obj_newlightuserdata(value, &valueObject);
    hks_obj_rawset_array(state, object, n, &valueObject);
}

inline void hksi_lua_rawset_array(lua_State * state, int index, int n) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    hks_obj_rawset_array(state, object, n, state->m_apistack.top - 1);
    --state->m_apistack.top;
}

inline int hksi_lua_next(lua_State * state, int index) {
    HksObject * object = hks::indexToHksObjectFast(state, index);
    HksObject * top = state->m_apistack.top;
    hks_obj_next(state, object, top - 1, top);
    state->m_apistack.top = top + 1;
    if (hks_obj_isnil(top - 1)) {
        state->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}

inline int lua_next(lua_State * state, int index) { return hksi_lua_next(state, index); }

inline unsigned __int64 hksi_lua_objlen(lua_State * state, int index) {
    int none;
    HksObject * object = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    return hks_obj_objlen(state, object);
}

inline unsigned __int64 lua_objlen(lua_State * state, int index) { return hksi_lua_objlen(state, index); }

inline unsigned __int64 hksi_lua_rawlength(lua_State * state, int index) {
    return hks_obj_rawlength(state, hks::indexToHksObjectFast(state, index));
}

inline int hksi_lua_status(lua_State * state) {
    switch (state->m_status) {
    case lua_State::NEW:
    case lua_State::RUNNING:
        return 0;
    case lua_State::YIELDED:
        return -2;
    case lua_State::DEAD_ERROR:
        return state->m_error;
    }
    return 0;
}

inline void hksi_lua_xmove(lua_State * from, lua_State * to, int count) {
    if (from == to)
        return;
    const HksObject * source = from->m_apistack.top - count;
    HksObject * target = to->m_apistack.top;
    for (__int64 i = count; i; --i)
        *target++ = *source++;
    to->m_apistack.top += count;
    from->m_apistack.top -= count;
}

inline void lua_xmove(lua_State * from, lua_State * to, int count) { hksi_lua_xmove(from, to, count); }

}  // namespace hkbInternal
