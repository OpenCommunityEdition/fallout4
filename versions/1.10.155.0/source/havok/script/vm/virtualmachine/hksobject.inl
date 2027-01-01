#pragma once
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/userdata.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal {

int hks_obj_isnumber(lua_State *, const HksObject *);
float hks_obj_tonumber(lua_State *, const HksObject *);
const char * hks_obj_tolstring(lua_State *, HksObject *, unsigned __int64 *);
HksObject hks_obj_newlstringhashed(lua_State *, const char *, unsigned __int64, unsigned int);
int hks_obj_lessthan(lua_State *, const HksObject *, const HksObject *);
int hks_obj_equal(lua_State *, const HksObject *, const HksObject *);
int hks_obj_rawequal(lua_State *, const HksObject *, const HksObject *);
void hks_obj_getfenv(lua_State *, const HksObject *, HksObject *);
int hks_obj_setfenv(lua_State *, const HksObject *, const HksObject *);
int hks_obj_getmetatable(lua_State *, const HksObject *, HksObject *);
int hks_obj_setmetatable(lua_State *, const HksObject *, const HksObject *);
HksObject hks_obj_gettable(lua_State *, HksObject, const HksObject *);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
void hks_obj_settable(lua_State *, const HksObject *, const HksObject *, const HksObject *);
void hks_obj_rawget(lua_State *, const HksObject *, const HksObject *, HksObject *);
void hks_obj_rawgeti(lua_State *, const HksObject *, int, HksObject *);
void hks_obj_rawset(lua_State *, const HksObject *, const HksObject *, const HksObject *);
void hks_obj_rawseti(lua_State *, const HksObject *, int, const HksObject *);
HksObject hks_obj_rawget_array(lua_State *, const HksObject *, int);
void hks_obj_rawset_array(lua_State *, const HksObject *, int, const HksObject *);
void hks_obj_next(lua_State *, const HksObject *, HksObject *, HksObject *);
unsigned __int64 hks_obj_objlen(lua_State *, const HksObject *);
unsigned __int64 hks_obj_rawlength(lua_State *, const HksObject *);
void hks_obj_gc_write_barrier(lua_State *, hks::ChunkHeader *, const HksObject *);

namespace hks { HksObject * indexToHksObjectSafe(lua_State *, int, int &); }

// The functions of the language are two types inside and one outside.
inline HksObjectType objectType(const HksObject * object) { return static_cast<HksObjectType>(object->t & 0xf); }

inline int hks_obj_type(const HksObject * object) {
    const int type = objectType(object);
    return type == TIFUNCTION || type == TCFUNCTION ? TFUNCTION : type;
}

inline int hks_obj_isboolean(const HksObject * object) {
    if (static_cast<unsigned char>(object->t & 0xf) == TBOOLEAN)
        return 1;
    return 0;
}

inline int hks_obj_isnil(const HksObject * object) {
    if ((object->t & 0xf) == TNIL)
        return 1;
    return 0;
}

inline int hks_obj_iscfunction(const HksObject * object) {
    if (static_cast<unsigned char>(object->t & 0xf) == TCFUNCTION)
        return 1;
    return 0;
}

inline int hks_obj_isifunction(const HksObject * object) {
    if (static_cast<unsigned char>(object->t & 0xf) == TIFUNCTION)
        return 1;
    return 0;
}

inline int hks_obj_isfunction(const HksObject * object) { return objectType(object) == TIFUNCTION || objectType(object) == TCFUNCTION; }
inline int hks_obj_isstring(const HksObject * object) { return objectType(object) == TNUMBER || objectType(object) == TSTRING; }
inline int hks_obj_istable(const HksObject * object) { return objectType(object) == TTABLE || objectType(object) == TSTRUCT; }
inline int hks_obj_isstruct(const HksObject * object) {
    if (static_cast<unsigned char>(object->t & 0xf) == TSTRUCT)
        return 1;
    return 0;
}

inline int hks_obj_isthread(const HksObject * object) {
    if (static_cast<unsigned char>(object->t & 0xf) == TTHREAD)
        return 1;
    return 0;
}

inline int hks_obj_isuserdata(const HksObject * object) { return objectType(object) == TUSERDATA || objectType(object) == TLIGHTUSERDATA; }

inline void hks_obj_newboolean(int value, HksObject * object) {
    object->v.boolean = value != 0;
    object->t = TBOOLEAN;
}

inline void hks_obj_newnil(HksObject * object) { object->t = TNIL; }

inline void hks_obj_newnumber(float value, HksObject * object) {
    object->v.number = value;
    object->t = TNUMBER;
}

inline void hks_obj_newinteger(int value, HksObject * object) {
    object->v.number = static_cast<float>(value);
    object->t = TNUMBER;
}

inline void hks_obj_newlightuserdata(void * value, HksObject * object) {
    object->v.ptr = value;
    object->t = TLIGHTUSERDATA;
}

inline int hks_obj_toboolean(const HksObject * object) {
    const int type = objectType(object);
    return type != TNIL && (type != TBOOLEAN || object->v.boolean);
}

inline void * hks_obj_touserdata(const HksObject * object) {
    const int type = objectType(object);
    if (type == TUSERDATA)
        return object->v.userData->getData();
    if (type == TLIGHTUSERDATA)
        return object->v.ptr;
    return 0;
}

// A string has no pointer.
inline const void * hks_obj_topointer(const HksObject * object) {
    switch (objectType(object)) {
    case TLIGHTUSERDATA:
    case TUSERDATA:
        return hks_obj_touserdata(object);
    case TTABLE:
    case TTHREAD:
    case TIFUNCTION:
    case TCFUNCTION:
    case TSTRUCT:
        return object->v.ptr;
    default:
        return 0;
    }
}

inline lua_State * hks_obj_tothread(HksObject * object) { return objectType(object) == TTHREAD ? object->v.thread : 0; }
inline void hksi_hks_obj_push(lua_State * state, const HksObject * object) { hks::S_API_STACK_PUSH(state, *object); }
inline void hks_obj_push(lua_State * state, const HksObject * object) { hks::S_API_STACK_PUSH(state, *object); }
inline void hks_obj_pop(lua_State * state, HksObject * object) { *object = hks::S_API_STACK_POP(state); }

inline void hks_obj_getstack(lua_State * state, int index, HksObject * object) {
    int none;
    const HksObject * source = hks::indexToHksObjectSafe(state, index, none);
    if (none)
        hks_obj_newnil(object);
    else
        *object = *source;
}

inline int hks_obj_tointeger(lua_State * state, const HksObject * object) { return static_cast<int>(hks_obj_tonumber(state, object)); }

}  // namespace hkbInternal

#include "havok/script/vm/virtualmachine/lua_impl.inl"
