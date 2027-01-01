#pragma once
#include <errno.h>
#include <string.h>
#include "havok/script/vm/lua.h"
#include "havok/script/vm/virtualmachine/lua_impl.inl"

namespace hkbInternal {

namespace hks {

static void pushstrerror(lua_State * state, const char * fileName) {
    int error = errno;
    char message[80];
    strerror_s(message, sizeof(message), error);
    if (fileName)
        lua_pushfstring(state, "%s: %s", fileName, message);
    else
        hksi_lua_pushstring(state, message);
    hksi_lua_pushinteger(state, error);
}

}  // namespace hks

}  // namespace hkbInternal
