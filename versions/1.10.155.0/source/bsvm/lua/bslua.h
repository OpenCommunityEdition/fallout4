#pragma once

struct luaL_Reg;

namespace BSVM {

namespace Lua {

struct LuaLibrary {
    const char *pName;
    luaL_Reg *pMethods;
};

}  // namespace Lua

}  // namespace BSVM
