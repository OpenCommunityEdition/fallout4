#pragma once
#include "havok/script/vm/lauxlib.h"
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/hksobject.inl"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/vm-functions.local.h"

namespace hkbInternal {

namespace hks {

// Returns 0 if the object is a number or a string that holds one.
inline int tonumber(const HksObject * object, float * number) {
    int type = objectType(object);
    if (type == TNUMBER) {
        *number = object->v.number;
        return 0;
    }
    if (type == TSTRING) {
        float value;
        if (stringToNumber(object->v.str->getData(), object->v.str->getLength(), value)) {
            *number = value;
            return 0;
        }
    }
    return 1;
}

inline int equalTObject(const HksObject * a, const HksObject * b) {
    if (objectType(a) != objectType(b))
        return 0;
    switch (objectType(a)) {
    case TNIL:
        return 1;
    case TBOOLEAN:
        return a->v.boolean == b->v.boolean;
    case TNUMBER:
        return a->v.number == b->v.number;
    default:
        return a->v.ptr == b->v.ptr;
    }
}

inline int callCFunction(lua_State * state, const cclosure * closure) {
    lua_CFunction function = closure->m_function;
    ++state->m_numberOfCCalls;
    if (state->m_numberOfCCalls > 128)
        hksi_luaL_error(state, "C stack overflow: too many (%d) nested C function calls.\n", 128);
    int numResults = function(state);
    --state->m_numberOfCCalls;
    return numResults;
}

}  // namespace hks

}  // namespace hkbInternal
