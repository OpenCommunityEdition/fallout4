#pragma once

namespace hkbInternal { struct lua_State; }

namespace hkbInternal {

struct luaL_Reg {
    const char * name;  // 0x0
    int (*f)(hkbInternal::lua_State *);  // 0x8
};

struct luaL_Buffer {
    char * p;  // 0x0
    int lvl;  // 0x8
    hkbInternal::lua_State * L;  // 0x10
    char buffer[512];  // 0x18
};

}  // namespace hkbInternal
