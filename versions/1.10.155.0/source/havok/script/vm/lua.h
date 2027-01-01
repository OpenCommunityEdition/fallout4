#pragma once

// Places that are no positions on the stack.
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

// Places that are no positions on the stack.
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

// Places that are no positions on the stack.
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

// Places that are no positions on the stack.
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

// Places that are no positions on the stack.
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

// Places that are no positions on the stack.
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

namespace hkbInternal {

enum HksType {
    LUA_TNONE = -1,
    LUA_TNIL,
    LUA_TBOOLEAN,
    LUA_TLIGHTUSERDATA,
    LUA_TNUMBER,
    LUA_TSTRING,
    LUA_TTABLE,
    LUA_TFUNCTION,
    LUA_TUSERDATA,
    LUA_TTHREAD,
    LUA_TUI64 = 11,
    LUA_TSTRUCT,
};

enum GCOperations {
    LUA_GCSTOP,
    LUA_GCRESTART,
    LUA_GCCOLLECT,
    LUA_GCCOUNT,
    LUA_GCCOUNTB,
    LUA_GCSTEP,
    LUA_GCSETPAUSE,
    LUA_GCSETSTEPMUL,
    LUA_GCCYCLES,
};

struct lua_Debug {
    int event;  // 0x0
    const char * name;  // 0x8
    const char * namewhat;  // 0x10
    const char * what;  // 0x18
    const char * source;  // 0x20
    int currentline;  // 0x28
    int nups;  // 0x2c
    int nparams;  // 0x30
    int ishksfunc;  // 0x34
    int linedefined;  // 0x38
    int lastlinedefined;  // 0x3c
    char short_src[512];  // 0x40
    int callstack_level;  // 0x240
    int is_tail_call;  // 0x244
};

}  // namespace hkbInternal
