// lua.hpp
// Lua header files for C++
// <<extern "C">> not supplied automatically because Lua also compiles as C++

extern "C" {
#include "bslua/lua.h"
#include "bslua/lualib.h"
#include "bslua/lauxlib.h"
}
