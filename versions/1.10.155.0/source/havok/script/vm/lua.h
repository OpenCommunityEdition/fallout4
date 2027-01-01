#pragma once

// Places that are no positions on the stack.
#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)
#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))

// What lua_resume returns for a coroutine that has yielded.
#define LUA_YIELD (-2)

#define LUA_HOOKLINE 2
#define LUA_HOOKCOUNT 3
#define LUA_MASKLINE (1 << LUA_HOOKLINE)
#define LUA_MASKCOUNT (1 << LUA_HOOKCOUNT)

namespace hkbInternal {

struct lua_State;

typedef int (*lua_CFunction)(lua_State *);
typedef void * (*lua_Alloc)(void *, void *, unsigned __int64, unsigned __int64);
typedef const char * (*lua_Reader)(lua_State *, void *, unsigned __int64 *);
typedef int (*lua_Writer)(lua_State *, const void *, unsigned __int64, void *);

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

typedef void (*lua_Hook)(lua_State *, lua_Debug *);

lua_State * lua_newstate(lua_Alloc allocator, void * userData);
lua_State * lua_newthread(lua_State * state);
lua_CFunction lua_atpanic(lua_State * state, lua_CFunction panic);
void lua_close(lua_State * state);
void lua_call(lua_State * state, int numArgs, int numResults);
int lua_pcall(lua_State * state, int numArgs, int numResults, int errorFunction);
int lua_cpcall(lua_State * state, lua_CFunction function, void * userData);
int lua_gc(lua_State * state, int operation, int data);
int lua_dump(lua_State * state, lua_Writer writer, void * data);
int lua_load(lua_State * state, lua_Reader reader, void * data, const char * chunkName);
const char * lua_pushfstring(lua_State * state, const char * format, ...);
const char * lua_pushvfstring(lua_State * state, const char * format, char * args);
const char * lua_typename(lua_State * state, int type);
void lua_concat(lua_State * state, int count);
void lua_createtable(lua_State * state, int numArray, int numHash);
int lua_error(lua_State * state);
lua_Alloc lua_getallocf(lua_State * state, void ** userData);
void lua_setallocf(lua_State * state, lua_Alloc allocator, void * userData);
void * lua_newuserdata(lua_State * state, unsigned __int64 size);
int lua_resume(lua_State * state, int numArgs);
int lua_yield(lua_State * state, int numResults);

lua_Hook lua_gethook(lua_State * state);
int lua_gethookcount(lua_State * state);
int lua_gethookmask(lua_State * state);
int lua_sethook(lua_State * state, lua_Hook hook, int mask, int count);
int lua_getinfo(lua_State * state, const char * what, lua_Debug * debug);
const char * lua_getlocal(lua_State * state, lua_Debug * debug, int n);
int lua_getstack(lua_State * state, int level, lua_Debug * debug);
const char * lua_getupvalue(lua_State * state, int functionIndex, int n);
const char * lua_setlocal(lua_State * state, lua_Debug * debug, int n);
const char * lua_setupvalue(lua_State * state, int functionIndex, int n);

}  // namespace hkbInternal
