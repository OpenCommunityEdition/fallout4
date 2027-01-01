#pragma once
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/userdata.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal {

// The functions of the language are two types inside and one outside.
inline int hks_obj_type(const HksObject * object) {
    const int type = RegType(*object);
    return type == TIFUNCTION || type == TCFUNCTION ? TFUNCTION : type;
}

inline int hks_obj_isboolean(const HksObject * object) { return RegType(*object) == TBOOLEAN; }
inline int hks_obj_isnil(const HksObject * object) { return RegType(*object) == TNIL; }
inline int hks_obj_iscfunction(const HksObject * object) { return RegType(*object) == TCFUNCTION; }
inline int hks_obj_isifunction(const HksObject * object) { return RegType(*object) == TIFUNCTION; }
inline int hks_obj_isfunction(const HksObject * object) { return RegType(*object) == TIFUNCTION || RegType(*object) == TCFUNCTION; }
inline int hks_obj_isstring(const HksObject * object) { return RegType(*object) == TNUMBER || RegType(*object) == TSTRING; }
inline int hks_obj_istable(const HksObject * object) { return RegType(*object) == TTABLE || RegType(*object) == TSTRUCT; }
inline int hks_obj_isstruct(const HksObject * object) { return RegType(*object) == TSTRUCT; }
inline int hks_obj_isthread(const HksObject * object) { return RegType(*object) == TTHREAD; }
inline int hks_obj_isuserdata(const HksObject * object) { return RegType(*object) == TUSERDATA || RegType(*object) == TLIGHTUSERDATA; }

inline void hks_obj_newboolean(int value, HksObject * object) {
    object->t = TBOOLEAN;
    object->v.boolean = value != 0;
}

inline void hks_obj_newnil(HksObject * object) { object->t = TNIL; }

inline void hks_obj_newnumber(float value, HksObject * object) {
    object->t = TNUMBER;
    object->v.number = value;
}

inline void hks_obj_newinteger(int value, HksObject * object) {
    object->t = TNUMBER;
    object->v.number = static_cast<float>(value);
}

inline void hks_obj_newlightuserdata(void * value, HksObject * object) {
    object->t = TLIGHTUSERDATA;
    object->v.ptr = value;
}

inline int hks_obj_toboolean(const HksObject * object) {
    const int type = RegType(*object);
    return type != TNIL && (type != TBOOLEAN || object->v.boolean);
}

inline void * hks_obj_touserdata(const HksObject * object) {
    const int type = RegType(*object);
    if (type == TUSERDATA)
        return object->v.userData->getData();
    if (type == TLIGHTUSERDATA)
        return object->v.ptr;
    return 0;
}

inline lua_State * hks_obj_tothread(HksObject * object) { return RegType(*object) == TTHREAD ? object->v.thread : 0; }
inline void hksi_hks_obj_push(lua_State * state, const HksObject * object) { hks::S_API_STACK_PUSH(state, *object); }
inline void hks_obj_push(lua_State * state, const HksObject * object) { hks::S_API_STACK_PUSH(state, *object); }
inline void hks_obj_pop(lua_State * state, HksObject * object) { *object = hks::S_API_STACK_POP(state); }

}  // namespace hkbInternal
