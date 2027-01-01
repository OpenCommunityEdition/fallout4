#include <ctype.h>
#include <direct.h>
#include <errno.h>
#include <intrin.h>
#include <limits.h>
#include <locale.h>
#include <malloc.h>
#include <math.h>
#include <new>
#include <setjmp.h>
#include <share.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <winsock2.h>
#include "havok/behavior/behavior/generator/script/lua/hkbluabase.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/havokenums.h"
#include "havok/script/vm/debugger/breakpoint.h"
#include "havok/script/vm/debugger/debugger.h"
#include "havok/script/vm/debugger/debugger.local.h"
#include "havok/script/vm/debugger/debuginstance.h"
#include "havok/script/vm/debugger/nettransport.h"
#include "havok/script/vm/debugger/nettransporttcpip.h"
#include "havok/script/vm/debugger/nettransporttcpip.local.h"
#include "havok/script/vm/lauxlib.h"
#include "havok/script/vm/lua.h"
#include "havok/script/vm/lualib.h"
#include "havok/script/vm/luaplus/luafunction.h"
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luaobject.inl"
#include "havok/script/vm/luaplus/luapluscd.h"
#include "havok/script/vm/luaplus/luastate.h"
#include "havok/script/vm/luaplus/luastate.inl"
#include "havok/script/vm/luaplus/luastate_dumpobject.local.h"
#include "havok/script/vm/luaplus/luastateoutfile.h"
#include "havok/script/vm/luaplus/luatableiterator.h"
#include "havok/script/vm/platform/file/filewindows.local.h"
#include "havok/script/vm/platform/memory/hks_dlmalloc.local.h"
#include "havok/script/vm/platform/memory/hks_dlmalloc_interface.h"
#include "havok/script/vm/platform/timers/hkstimerswin.inl"
#include "havok/script/vm/virtualmachine/apistackcheck.h"
#include "havok/script/vm/virtualmachine/compiler/bytecodecompatibility.h"
#include "havok/script/vm/virtualmachine/compiler/bytecodereader.h"
#include "havok/script/vm/virtualmachine/compiler/bytecodewriter.h"
#include "havok/script/vm/virtualmachine/compiler/compilerinterface.local.h"
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparseacceptor.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparser.h"
#include "havok/script/vm/virtualmachine/compiler/compilerreader.h"
#include "havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h"
#include "havok/script/vm/virtualmachine/compiler/compilerstateinterface.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"
#include "havok/script/vm/virtualmachine/compiler/preprocessor.h"
#include "havok/script/vm/virtualmachine/debug/hooks.h"
#include "havok/script/vm/virtualmachine/hksextendedapi.h"
#include "havok/script/vm/virtualmachine/hksinternal.h"
#include "havok/script/vm/virtualmachine/hksobject.inl"
#include "havok/script/vm/virtualmachine/hksstruct.h"
#include "havok/script/vm/virtualmachine/hksstruct.inl"
#include "havok/script/vm/virtualmachine/kernel/callstack.h"
#include "havok/script/vm/virtualmachine/kernel/callstack.inl"
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/kernel/instruction.h"
#include "havok/script/vm/virtualmachine/kernel/interpreter.h"
#include "havok/script/vm/virtualmachine/kernel/interpreter.local.h"
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/kernel/upvalue.h"
#include "havok/script/vm/virtualmachine/kstable/table.h"
#include "havok/script/vm/virtualmachine/lib/lib-base.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-io.h"
#include "havok/script/vm/virtualmachine/lib/lib-io.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-serialize.h"
#include "havok/script/vm/virtualmachine/lib/lib-serialize.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-string-regex.h"
#include "havok/script/vm/virtualmachine/lib/lib-string-regex.local.h"
#include "havok/script/vm/virtualmachine/lua_impl.inl"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollectorweights.h"
#include "havok/script/vm/virtualmachine/memory/memorymanager.h"
#include "havok/script/vm/virtualmachine/memoryutils.h"
#include "havok/script/vm/virtualmachine/memoryutils.local.h"
#include "havok/script/vm/virtualmachine/metatable.h"
#include "havok/script/vm/virtualmachine/profile/instructionprofiler.h"
#include "havok/script/vm/virtualmachine/profile/instructionprofiler.local.h"
#include "havok/script/vm/virtualmachine/serialization/serializer.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/string/internstring.h"
#include "havok/script/vm/virtualmachine/string/staticstring.h"
#include "havok/script/vm/virtualmachine/userdata.h"
#include "havok/script/vm/virtualmachine/utils.h"
#include "havok/script/vm/virtualmachine/visitors/heapassertions.h"
#include "havok/script/vm/virtualmachine/visitors/heapvisitor.h"
#include "havok/script/vm/virtualmachine/visitors/heapvisualizer.h"
#include "havok/script/vm/virtualmachine/visitors/memoryallocationsbytype.h"
#include "havok/script/vm/virtualmachine/visitors/reachablechunksarevalid.h"
#include "havok/script/vm/virtualmachine/vm-aux.local.h"
#include "havok/script/vm/virtualmachine/vm-core.inl"
#include "havok/script/vm/virtualmachine/vm-functions.local.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { const char *getlocal(hkbInternal::lua_State *, const hkbInternal::lua_Debug *, int); }
namespace hkbInternal { const char *hksi_luaL_typename(lua_State *, int); }
namespace hkbInternal { int hksi_hksL_loadstring(lua_State *, const HksCompilerSettings &, const char *); }
namespace hkbInternal { namespace LuaPlus { extern void (*g_errorFunction)(lua_State *, const char *); } }
namespace hkbInternal { namespace hks { static inline unsigned __int64 networkToHost64(unsigned __int64 value) { unsigned long * halves = reinterpret_cast<unsigned long *>(&value); unsigned long low = halves[0]; halves[0] = ntohl(static_cast<unsigned long>(value >> 32)); halves[1] = ntohl(low); return value; } static inline unsigned __int64 hostToNetwork64(unsigned __int64 value) { unsigned long * halves = reinterpret_cast<unsigned long *>(&value); unsigned long low = halves[0]; halves[0] = htonl(static_cast<unsigned long>(value >> 32)); halves[1] = htonl(low); return value; } } }
namespace hkbInternal { void lua_close(lua_State *); }
namespace hkbInternal { int hks_obj_setmetatable(lua_State *, const HksObject *, const HksObject *); }
namespace hkbInternal { namespace hks { int Compiler(lua_State *, const HksCompilerSettings &, const char *(*)(lua_State *, void *, unsigned __int64 *), void *, const char *); } }
namespace hkbInternal { namespace hks { namespace StructUtil { StructInst *newInstance(lua_State *, const StructProto *); } } }
namespace hkbInternal { namespace hks { void setMetaTable(lua_State *, const HksObject *, const HksObject *); } }
namespace hkbInternal { void hksi_luaL_addchar(luaL_Buffer *, char); }
namespace hkbInternal { void hksi_luaL_addlstring(luaL_Buffer *, const char *, unsigned __int64); }
namespace hkbInternal { void hksi_luaL_addstring(luaL_Buffer *, const char *); }
namespace hkbInternal { void hksi_luaL_addvalue(luaL_Buffer *); }
namespace hkbInternal { int luaL_argerror(lua_State *, int, const char *); }
namespace hkbInternal { int hksi_luaL_argerror(lua_State *, int, const char *); }
namespace hkbInternal { void hksi_luaL_buffinit(lua_State *, luaL_Buffer *); }
namespace hkbInternal { int hksi_lua_type(lua_State *, int); }
namespace hkbInternal { const char *hksi_luaL_checklstring(lua_State *, int, unsigned __int64 *); }
namespace hkbInternal { float hksi_lua_tonumber(lua_State *, int); }
namespace hkbInternal { int hksi_lua_isnumber(lua_State *, int); }
namespace hkbInternal { int luaL_typerror(lua_State *, int, const char *); }
namespace hkbInternal { void hksi_luaL_checkstack(lua_State *, int, const char *); }
namespace hkbInternal { void hksi_luaL_checktype(lua_State *, int, int); }
namespace hkbInternal { const char *hksi_lua_typename(lua_State *, int); }
namespace hkbInternal { int hksi_luaL_typerror(lua_State *, int, const char *); }
namespace hkbInternal { int hksi_luaL_getmetafield(lua_State *, int, const char *); }
namespace hkbInternal { int hksi_luaL_loadbuffer(lua_State *, const char *, unsigned __int64, const char *); }
namespace hkbInternal { int hksi_hksL_loadbuffer(lua_State *, const HksCompilerSettings &, const char *, unsigned __int64, const char *); }
namespace hkbInternal { int hksL_loadfile(lua_State *, const HksCompilerSettings &, const char *); }
namespace hkbInternal { int hksi_luaL_loadstring(lua_State *, const char *); }
namespace hkbInternal { lua_State *hks_newstate(const HksStateSettings &); }
namespace hkbInternal { int hksi_lua_isnone(lua_State *, int); }
namespace hkbInternal { int hksi_lua_isnil(lua_State *, int); }
namespace hkbInternal { int luaL_checkinteger(lua_State *, int); }
namespace hkbInternal { const char *hksi_luaL_optlstring(lua_State *, int, const char *, unsigned __int64 *); }
namespace hkbInternal { float luaL_checknumber(lua_State *, int); }
namespace hkbInternal { char *hksi_luaL_prepbuffer(luaL_Buffer *); }
namespace hkbInternal { void hksi_luaL_pushresult(luaL_Buffer *); }
namespace hkbInternal { int hksi_luaL_ref(lua_State *, int); }
namespace hkbInternal { const char *hksi_lua_pushfstring(lua_State *, const char *, ...); }
void *hkLuaMemoryCallback(void *, void *, unsigned __int64, unsigned __int64);
extern hkbInternal::HksCompilerSettings s_defaultCompilerSettings;
namespace hkbInternal { namespace hks { void *getMemoryNoSweep(lua_State *, unsigned __int64, AllocTypes); } }
namespace hkbInternal { namespace hks { void closePendingUpvalues(lua_State *, HksObject *); } }
namespace hkbInternal { void hksi_lua_createtable(lua_State *, int, int); }
namespace hkbInternal { void hksi_luaL_unref(lua_State *, int, int); }
namespace hkbInternal { void luaL_openlibs(lua_State *); }
namespace hkbInternal { void hks_obj_getstack(lua_State *, int, HksObject *); }
namespace hkbInternal { unsigned __int64 hks_obj_objlen(lua_State *, const HksObject *); }
namespace hkbInternal { int hksf_fclose(HksFile *, bool); }
namespace hkbInternal { int hksi_luaL_error(lua_State *, const char *, ...); }
namespace hkbInternal { namespace hks { void *getMemoryNoHeader(lua_State *, unsigned __int64, AllocTypes); } }
namespace hkbInternal { namespace hks { extern const char *s_compilerTypeName[16]; } }
namespace hkbInternal { namespace hks { namespace StructUtil { const StructProto *findProto(lua_State *, InternString *); } } }
namespace hkbInternal { namespace hks { namespace StructUtil { int canAddAnotherProto(lua_State *); } } }
namespace hkbInternal { namespace hks { namespace StructUtil { const StructProto *newStructProto(lua_State *, const StructProto *); } } }
namespace hkbInternal { namespace hks { namespace StructUtil { HksObjectType resolveType(InternString *); } } }
extern int (*hksErrorFunction)(const char *, const int, const char *, const unsigned int, const char *, const char *);
namespace hkbInternal { void hksi_lua_call(lua_State *, int, int); }
namespace hkbInternal { void hksi_lua_concat(lua_State *, int); }
namespace hkbInternal { int hksi_lua_cpcall(lua_State *, int (*)(lua_State *), void *); }
namespace hkbInternal { int hksi_hks_dump(lua_State *, int (*)(lua_State *, const void *, unsigned __int64, void *), void *, HksBytecodeStrippingLevel); }
namespace hkbInternal { int hksi_lua_error(lua_State *); }
namespace hkbInternal { int hksi_lua_gc(lua_State *, int, int); }
namespace hkbInternal { int hksi_lua_load(lua_State *, const char *(*)(lua_State *, void *, unsigned __int64 *), void *, const char *); }
namespace hkbInternal { lua_State *hksi_hks_newstate(const HksStateSettings &); }
namespace hkbInternal { lua_State *hksi_lua_newthread(lua_State *); }
namespace hkbInternal { void *hksi_lua_newuserdata(lua_State *, unsigned __int64); }
namespace hkbInternal { int hksi_lua_pcall(lua_State *, int, int, int); }
namespace hkbInternal { const char *hksi_lua_pushvfstring(lua_State *, const char *, char *); }
namespace hkbInternal { int hksi_lua_resume(lua_State *, int); }
namespace hkbInternal { void hksi_lua_setallocf(lua_State *, void *(*)(void *, void *, unsigned __int64, unsigned __int64), void *); }
namespace hkbInternal { int hksi_lua_yield(lua_State *, int); }
namespace hkbInternal { void hksi_hks_pushnamedcclosure(lua_State *, int (*)(lua_State *), int, const char *, int); }
namespace hkbInternal { void hksi_hks_dumpstats(lua_State *); }
namespace hkbInternal { int hksi_hks_load(lua_State *, const HksCompilerSettings &, const char *(*)(lua_State *, void *, unsigned __int64 *), void *, const char *); }
namespace hkbInternal { void hksi_hks_setname(lua_State *, const char *); }
namespace hkbInternal { const char *hksi_hks_getname(lua_State *); }
namespace hkbInternal { void hksi_hks_graphheap(lua_State *, const char *); }
namespace hkbInternal { void hksi_hks_memorystats(lua_State *, const char *); }
namespace hkbInternal { int hksi_lua_gethookcount(lua_State *); }
namespace hkbInternal { int hksi_lua_gethookmask(lua_State *); }
namespace hkbInternal { int hksi_lua_sethook(lua_State *, void (*)(lua_State *, lua_Debug *), int, int); }
namespace hkbInternal { int hksi_lua_getinfo(lua_State *, const char *, lua_Debug *); }
namespace hkbInternal { const char *hksi_lua_getlocal(lua_State *, lua_Debug *, int); }
namespace hkbInternal { int hksi_lua_getstack(lua_State *, int, lua_Debug *); }
namespace hkbInternal { const char *hksi_lua_getupvalue(lua_State *, int, int); }
namespace hkbInternal { const char *hksi_lua_setlocal(lua_State *, lua_Debug *, int); }
namespace hkbInternal { const char *hksi_lua_setupvalue(lua_State *, int, int); }
namespace hkbInternal { int hksi_hks_error(lua_State *, HksError); }
namespace hkbInternal { void hksi_hks_pushcclosure(lua_State *, int (*)(lua_State *), int, const char *, int, int); }
namespace hkbInternal { void hksi_hks_setfname(lua_State *, const char *); }
namespace hkbInternal { void hksi_hks_setgcweights(lua_State *, const hks::HksGcWeights &); }
namespace hkbInternal { const hks::HksGcWeights &hksi_hks_getgcweights(lua_State *); }
namespace hkbInternal { int hksi_hks_debugprint(lua_State *, int); }
namespace hkbInternal { int hksi_hks_debugbreakpoint(lua_State *, const char *); }
namespace hkbInternal { const char *hksi_hks_structname(lua_State *, int); }
namespace hkbInternal { int hksi_hks_structid(lua_State *, int); }
namespace hkbInternal { void hksi_hks_newstruct(lua_State *, const char *, int); }
namespace hkbInternal { void hksi_hksL_checkstruct(lua_State *, int, const char *, int); }
namespace hkbInternal { void hksi_hks_combine(lua_State *, int, const char *); }
namespace hkbInternal { namespace hks { extern const char *TypeName[15]; } }
namespace hkbInternal { void hksi_luaL_where(lua_State *, int); }
namespace hkbInternal { void hksi_hks_traceback(lua_State *, lua_State *, int, int); }
namespace hkbInternal { void hksi_hksL_checktable(lua_State *, int); }
namespace hkbInternal { namespace hks { void hksi_prepareLError(lua_State *, const char *, const char *, char *); } }
namespace hkbInternal { namespace hks { static const char HKS_DUMP_SIGNATURE[] = "\033Lua"; } }
namespace hkbInternal { namespace hks { struct BytecodeHeader { char m_signature[4]; char m_version; char m_format; char m_littleEndian; char m_intSize; char m_sizeTSize; char m_instructionSize; char m_numberSize; char m_integral; char m_compatibility; char m_shared; }; } }
namespace hkbInternal { namespace hks { static inline unsigned int getPrototypeOperand(const hksInstruction * pc) { return (pc->code >> 8) & 0x1ffff; } static inline void setPrototypeOperand(hksInstruction * pc, unsigned short id) { pc->code &= ~0x1ffff00u; pc->code |= (static_cast<unsigned __int64>(id) << 8) & 0x1ffff00; } } }
namespace hkbInternal { namespace hks { void CompilerFunc(lua_State * state, void * data, int, const hksInstruction *); } }
namespace hkbInternal { namespace hks { /* Strings are never removed from weak tables. */ static inline int isWeakType(HksObjectType type) { return ((type - TTABLE) & ~7) == 0 && type != TUI64; } } }
namespace hkbInternal { namespace hks { int struct_describe(lua_State * state); } }
namespace hkbInternal { namespace hks { int struct_create(lua_State * state); } }
namespace hkbInternal { namespace hks { int struct_isdefined(lua_State * state); } }
namespace hkbInternal { namespace hks { const char * base_load_reader(lua_State * state, void * data, unsigned __int64 * size); } }
namespace hkbInternal { namespace hks { int base_hpairs(lua_State * state); } }
namespace hkbInternal { namespace hks { int base_getmetatable(lua_State * state); } }
namespace hkbInternal { namespace hks { /* The functions take a coroutine as an optional first argument. */ static inline lua_State * getThread(lua_State * state, int & arg) { arg = hksi_lua_type(state, 1) == LUA_TTHREAD; return arg ? hksi_lua_tothread(state, 1) : state; } } }
namespace hkbInternal { namespace hks { static inline void setStringField(lua_State * state, const char * name, const char * value) { hksi_lua_pushstring(state, value); hksi_lua_setfield(state, -2, name); } } }
namespace hkbInternal { namespace hks { static inline void setNumberField(lua_State * state, const char * name, int value) { hksi_lua_pushinteger(state, value); hksi_lua_setfield(state, -2, name); } } }
namespace hkbInternal { namespace hks { int debug_getinfo(lua_State * state); } }
namespace hkbInternal { namespace hks { int debug_inspect(lua_State * state); } }
namespace hkbInternal { namespace hks { int io_read_file(lua_State * state); } }
namespace hkbInternal { namespace hks { int io_readline(lua_State * state, HksFile * file); } }
namespace hkbInternal { namespace hks { int io_input_or_output(lua_State * state, int index, const char * mode); } }
namespace hkbInternal { namespace hks { int io_type(lua_State * state); } }
namespace hkbInternal { namespace hks { int os_setlocale(lua_State * state); } }
namespace hkbInternal { namespace hks { int os_time(lua_State * state); } }
namespace hkbInternal { namespace hks { int lessthan(lua_State * state, int a, int b, int noFunction); } }
namespace hkbInternal { namespace hks { int table_maxn(lua_State * state); } }
namespace hkbInternal { namespace hks { int table_concat(lua_State * state); } }
namespace hkbInternal { namespace hks { /* What stands before a value: its type, or one of these. A replacement is found in the table of permanent objects; a call is a function that makes the object. */ enum SerializerTag { SERIALIZER_REFERENCE = 14, SERIALIZER_PERMANENT, SERIALIZER_CALL, SERIALIZER_FENCE, SERIALIZER_UPVALUE }; } }
namespace hkbInternal { void hksI_openlib(lua_State * state, const char * libraryName, const luaL_Reg * functions, int numUpvalues, int isHksFunction); }
namespace hkbInternal { const char * getLuaLocal(const Method * method, const hksInstruction * pc, int n); }
namespace hkbInternal { void getFunctionName(lua_State * state, lua_Debug * record); }

// The allocator of the script's states: realloc with the memory router of the thread.
void * hkLuaMemoryCallback(void *, void *block, unsigned __int64 oldSize, unsigned __int64 newSize) {
    if (oldSize == 0) {
        void * newBlock = 0;
        if (newSize != 0) {
            newBlock = hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(newSize));
            if (block)
                hkString::memCpy(newBlock, block, static_cast<int>(oldSize));
        }
        return newBlock;
    }
    if (block)
        hkMemoryRouter::getInstance().heap().blockFree(block, static_cast<int>(oldSize));
    return 0;
}

namespace hkbInternal {

void hksf_debugprintf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    hksf_debugvprintf(format, args);
    va_end(args);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void BreakpointList::Init(Debugger *parent) {
    for (unsigned int i = 0; i < 128; ++i)
        m_list[i] = 0;
    m_parent = parent;
    m_first = 0;
}

void pushCompatibilityErrorString(lua_State *state, char settings) {
    hksi_lua_pushlstring(state, "Header mismatch when loading bytecode. The following build settings differ:", 75);
    int count = 1;
    if (!(settings & 1)) {
        hksi_lua_pushlstring(state, " HKS_GETGLOBAL_MEMOIZATION", 26);
        ++count;
    }
    if (!(settings & 2)) {
        hksi_lua_pushlstring(state, " HKS_STRUCTURE_EXTENSION_ON", 27);
        ++count;
    }
    if (settings & 4) {
        hksi_lua_pushlstring(state, " HKS_SELF", 9);
        ++count;
    }
    if (settings & 8) {
        hksi_lua_pushlstring(state, " HKS_WITHDOUBLES", 16);
        ++count;
    }
    if (settings & 16) {
        hksi_lua_pushlstring(state, " HKS_WITHNATIVEINT", 18);
        ++count;
    }
    hksi_lua_concat(state, count);
}

ApiStackCheck::ApiStackCheck(lua_State *state, int base, int delta1, int delta2) {
    int top = hksi_lua_gettop(state);
    m_state = state;
    m_top = top;
    m_delta2 = base + delta2;
    m_delta1 = base + delta1;
}

HeapAssertions::HeapAssertions(lua_State *apLua_State) : state(apLua_State) {
    run();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void *hksAlloc(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return _aligned_malloc(aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Visitor::reset() {
    if (visited) {
        visited->destroy(m_state);
        visited = 0;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hkss_stringCopy(char *destination, unsigned __int64 size, const char *source) {
    strncpy_s(destination, size, source, _TRUNCATE);
    destination[size - 1] = 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void netTransport::testBufferOverFlow(unsigned __int64 aiValue, bool abValue) {
    if (m_recvBufferSize < aiValue) {
        void *pAllocate = m_parent->Allocate(0, 0, aiValue);
        if (m_recvBuffer) {
            if (abValue)
                memcpy(pAllocate, m_recvBuffer, m_recvBufferSize);
            m_parent->Allocate(m_recvBuffer, m_recvBufferSize, 0);
        }
        m_recvBuffer = static_cast<char *>(pAllocate);
        m_recvBufferSize = aiValue;
    }
}

MemoryBuffer::MemoryBuffer(lua_State *apLua_State) : m_state(apLua_State) {
    void *pMemoryNoHeader = getMemoryNoHeader(apLua_State, 1024, Alloc_Serialize_MemBuffer);
    m_size = 1024;
    m_curr = 0;
    m_data = static_cast<char *>(pMemoryNoHeader);
}

cclosure * cclosure::Create(lua_State *state, int (*function)(lua_State *), int numUpvalues, int internal, int profileAsFunction) {
    cclosure * closure = static_cast<cclosure *>(getMemory(state, sizeof(cclosure) + (static_cast<__int64>(numUpvalues) - 1) * sizeof(HksObject), Alloc_CClosure));
    closure->m_function = function;
    closure->m_env = GetCurrentCallingEvironment(state);
    closure->m_numUpvalues = static_cast<short>(numUpvalues);
    closure->m_flags = 0;
    if (internal)
        closure->m_flags = 1;
    if (profileAsFunction)
        closure->m_flags |= 4;
    HksObject * values = state->m_apistack.top - numUpvalues;
    for (int i = 0; i < numUpvalues; ++i)
        closure->m_upvalues[i] = values[i];
    closure->m_name = 0;
    return closure;
}

void Method::setName(GarbageCollector &collector, const HksObject &name) {
    m_debug->name = name.v.str;
    GC_WRITE_BARRIER(collector, this, &name);
}

void SimpleCompilerState::pushTokenText(const CompilerToken &token) {
    char text[129];
    switch (token.getId()) {
    case CompilerTokens::TK_NUMBER:
    case CompilerTokens::TK_NAME:
    case CompilerTokens::TK_STRING: {
        const HksCharacterBuffer & buffer = m_lexer->getCurrentTokBuffer();
        unsigned __int64 length = buffer.getDataLen();
        hksi_lua_pushlstring(m_state, buffer.getBuffer(), length);
        break;
    }
    default:
        token.toString(text, 128);
        hksi_lua_pushlstring(m_state, text, strlen(text));
        break;
    }
}

void UpValue::close(lua_State *state) {
    m_storage = *loc;
    loc = &m_storage;
    GC_WRITE_BARRIER(state->m_global->m_collector, this, loc);
}

int netTransportTCPIP::getNetworkErrorCode() { return WSAGetLastError(); }

void HksGcWeights::initialize() {
    m_removeString = 60;
    m_finalizeUserdataNoMM = 84;
    m_finalizeUserdataGcMM = 120;
    m_cleanCoroutine = 24;
    m_removeWeak = 60;
    m_markObject = 12;
    m_traverseString = 3;
    m_traverseUserdata = 4;
    m_traverseCoroutine = 4;
    m_traverseWeakTable = 4;
    m_freeChunk = 192;
    m_sweepTraverse = 12;
}

HksCharacterBuffer::HksCharacterBuffer(lua_State *apLua_State, unsigned __int64 aiValue) : m_state(apLua_State), m_bufferSize(aiValue),
                                       m_dataLen(0) {
    m_buffer = static_cast<char *>(getMemoryNoHeader(apLua_State, aiValue, Alloc_CharacterBuffer));
}

UserData * UserData::Create(lua_State *state, unsigned __int64 size) {
    UserData * userData = static_cast<UserData *>(getMemoryNoSweep(state, sizeof(UserData) - sizeof(userData->m_data) + size, Alloc_UserData));
    userData->m_meta = 0;
    userData->m_env = GetCurrentCallingEvironment(state);
    state->m_global->m_userDataList.addToStart(userData);
    return userData;
}

static int coroutine_create(lua_State *state) {
    luaL_argcheck(state, hksi_lua_isfunction(state, 1) && !hksi_lua_iscfunction(state, 1), 1, "Lua function expected");
    lua_State * coroutine = lua_newthread(state);
    hksi_lua_pushvalue(state, 1);
    hksi_lua_xmove(state, coroutine, 1);
    return 1;
}

HeapAssertions::~HeapAssertions() {
    run();
}

void CallStack::initApiStack(lua_State *state, lua_State *thread) {
    HksObject * stack = static_cast<HksObject *>(getMemoryNoHeader(state, 55 * sizeof(HksObject), Alloc_State_APIStack));
    memset(stack, 0, 55 * sizeof(HksObject));
    thread->m_apistack.base = stack;
    thread->m_apistack.top = stack;
    thread->m_apistack.alloc_top = stack + 50;
    thread->m_apistack.bottom = stack;
}

CompilerReader::CompilerReader(lua_State *state, const char * (*reader)(lua_State *, void *, unsigned __int64 *), void *userData)
    : m_state(state), m_reader(reader), m_userData(userData) {
    m_streamState = STREAM_OK;
    m_bytesRemaining = 0;
    m_bufferPos = 0;
    advance();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaState *LuaState::Create(bool abValue) {
    HksStateSettings kHksStateSettings;
    return Create(kHksStateSettings, abValue);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static const char * const s_chunkTypeNames[] = {"LUA_STATE", "LUA_STATE_CALLSTACK", "LUA_STATE_APISTACK", "STRING_TABLE", "STRINGS", "GARBAGECOLLECTOR_GREY_STACK", "GARBAGECOLLECTOR_RESUME_STACK", "GARBAGECOLLECTOR_WEAK_STACK", "USERDATA", "HASHTABLE", "HASHTABLE_HASH_DATA", "HASHTABLE_ARRAY_DATA", "STRUCT_INSTANCE", "C_FUNCTION", "HKS_CLOSURE", "UPVALUES", "LUA_METHOD", "LUA_METHOD_DEBUG_LINES", "LUA_METHOD_DEBUG_UPVALUES", "LUA_METHOD_DEBUG_LOCALS", "LUA_METHOD_INSTRUCTIONS", "LUA_METHOD_CONSTANTS", "LUA_METHOD_CHILDREN", "TOTAL_CHUNK_ALLOCATION_TYPES"};

void MemoryAllocationsByType::print(lua_State * state, const char * name) {
    void * allocatorData;
    lua_Alloc allocator = hksi_lua_getallocf(state, &allocatorData);
    HksFile * file = hksf_fopen(name, "w", allocator, allocatorData);
    if (!file)
        return;
    unsigned __int64 total = 0;
    for (int i = 0; i < TOTAL_CHUNK_ALLOCATION_TYPES; ++i)
        total += m_bytes[i];
    hksf_fprintf(file, "[   count | total bytes | percent ]\n");
    for (int i = 0; i < TOTAL_CHUNK_ALLOCATION_TYPES; ++i) {
        unsigned int bytes = static_cast<unsigned int>(m_bytes[i]);
        hksf_fprintf(file, "[ %7lu | %11lu |   %5.2f ] %s\n", static_cast<unsigned int>(m_count[i]), bytes, static_cast<double>(bytes) / static_cast<double>(total) * 100.0, s_chunkTypeNames[i]);
    }
    hksf_fprintf(file, "%5.2fkb live data in heap\n", static_cast<double>(total) / 1024.0);
    hksf_fclose(file, true);
}

static int struct_totable(lua_State *state) {
    luaL_checkany(state, 1);
    if (hksi_lua_type(state, 1) == TSTRUCT)
        hksL_totable(state);
    else
        luaL_checktype(state, 1, TTABLE);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksFree(void *apBuffer) {
    _aligned_free(apBuffer);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int netTransportTCPIP::isNetworkingConfigured() {
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AddToLinkedList(LuaState *state) {
    m_state = state;
    if (!GetCState()->m_global->m_luaplusObjectList) {
        GetCState()->m_global->m_luaplusObjectList = this;
        m_next = 0;
    } else {
        m_next = GetCState()->m_global->m_luaplusObjectList;
        GetCState()->m_global->m_luaplusObjectList = this;
        m_next->m_prev = this;
    }
    m_prev = 0;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hks_seterrorfunction(int (*apValue)(const char *, int, const char *, unsigned int, const char *, const char *)) {
    hksErrorFunction = reinterpret_cast<int (*)(const char *, const int, const char *, const unsigned int, const char *,
        const char *)>(apValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline IProfiler::IProfiler(const char *name) : m_opcodeName(name) {}

int netTransportTCPIP::isInvalidSocket(unsigned __int64 aiValue) {
    return aiValue == 0xFFFFFFFFFFFFFFFF ? 1 : 0;
}

static char as_lower(char c) {
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

inline IProfiler::~IProfiler() {}

int OutOfMemoryError(lua_State *state, unsigned __int64 size) {
    state->m_global->m_collector.clearValue();
    S_API_STACK_PUSH(state, state->m_global->m_staticStringCache.getStringObject(STATIC_STRING_OUT_OF_MEMORY));
    hksi_hks_error(state, LUA_ERRMEM);
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_rawgetslot_outofline(lua_State *state, const StructInst *instance, InternString *name) {
    const StructSlot * slot = instance->getProto()->findSlot(name);
    if (!slot) {
        hksi_lua_pushnil(state);
        return;
    }
    S_API_STACK_PUSH(state, instance->getAsRegister(slot));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

ApiStackCheck::~ApiStackCheck() {}

HksCharacterBuffer::~HksCharacterBuffer() {
    m_state->m_global->m_memory.release(m_buffer, m_bufferSize, Alloc_CharacterBuffer);
    m_bufferSize = 0;
    m_buffer = 0;
}

static void endianSwap(char *bytes, unsigned __int64 size) {
    char byte;
    switch (size) {
    case 2:
        byte = bytes[0];
        bytes[0] = bytes[1];
        bytes[1] = byte;
        break;
    case 4:
        byte = bytes[0];
        bytes[0] = bytes[3];
        bytes[3] = byte;
        byte = bytes[1];
        bytes[1] = bytes[2];
        bytes[2] = byte;
        break;
    case 8:
        byte = bytes[0];
        bytes[0] = bytes[7];
        bytes[7] = byte;
        byte = bytes[1];
        bytes[1] = bytes[6];
        bytes[6] = byte;
        byte = bytes[2];
        bytes[2] = bytes[5];
        bytes[5] = byte;
        byte = bytes[3];
        bytes[3] = bytes[4];
        bytes[4] = byte;
        break;
    }
}

void HeapAssertions::run() {
    if (!state)
        return;
    HksGlobal * global = state->m_global;
    int & count = global->m_heapAssertionCount;
    if (global->m_heapAssertionFrequency > 0) {
        count = count + 1;
        if (count == global->m_heapAssertionFrequency) {
            ReachableChunksAreValid visitor(state);
            visitor.visit(state);
            count = 0;
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void RegisterErrorCallback(void (*apValue)(lua_State *, const char *)) {
    g_errorFunction = apValue;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit(lua_State *apLua_State) {
    visit_item(apLua_State);
}

void debug_checkLineAndCountImpl(lua_State *state, const HksClosure *closure, const hksInstruction *pc) {
    DebugHook & hook = state->m_debugHook;
    const hksInstruction * previous = hook.m_prevPC;
    if (hook.m_mask & LUA_MASKLINE) {
        if (!sameLine(closure->m_method, previous, pc))
            debug_hook_call(state, LUA_HOOKLINE, pc, closure->m_method->m_debug->lineInfo.data[pc - closure->m_method->instructions.data]);
    }
    ++hook.m_counter;
    if ((hook.m_mask & LUA_MASKCOUNT) && hook.m_counter >= hook.m_count) {
        debug_hook_call(state, LUA_HOOKCOUNT, pc, -1);
        hook.m_counter = 0;
    }
    hook.m_prevPC = pc;
}

// Keeps the instruction at which the debugger was entered. Only the outermost one sets it.
__forceinline Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger *debugger, lua_State *state) {
    if (!debugger->m_entryPC) {
        m_debugger = debugger;
        const hksInstruction * pc = 0;
        int level = state->m_callStack.getLevel();
        if (level >= 0)
            pc = state->m_callStack.getPC(state, level);
        debugger->m_entryPC = !pc ? reinterpret_cast<const hksInstruction *>(-1) : pc;
    } else {
        m_debugger = 0;
    }
}

HksObject HKS_METATABLE_GET(const lua_State *state, Metatable *metatable, Metamethod method) {
    if (metatable->isStruct())
        return HKS_METATABLE_GET(state, metatable->toStruct(), method);
    return HKS_METATABLE_GET(state, metatable->toTable(), method);
}

void Serializer::unpersistReference() {
    int reference = static_cast<int>(readKsSize());
    hksi_lua_rawgeti(m_state, 2, reference);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaState *LuaState::Create(HksStateSettings &arHksStateSettings, bool abValue) {
    arHksStateSettings.m_heapAssertionFrequency = -1;
    lua_State *pHks_newstate = hks_newstate(arHksStateSettings);
    if (abValue)
        luaL_openlibs(pHks_newstate);
    return reinterpret_cast<LuaState *>(pHks_newstate);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int netTransportTCPIP::initializeNetworking() {
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
        return -1;
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int (*hks_geterrorfunction())(const char *, int, const char *, unsigned int, const char *, const char *) { return hksErrorFunction; }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int netTransportTCPIP::setNonBlocking() {
    u_long mode = 1;
    return ioctlsocket(m_sock, FIONBIO, &mode);
}

static bool heavy(const HksObject &object) {
    unsigned int type = object.t & 0xf;
    if (type - TSTRING <= TCFUNCTION - TSTRING || type == TSTRUCT)
        return true;
    return false;
}

static int coroutine_resume_helper(lua_State *state, lua_State *coroutine, int numArgs) {
    hksi_lua_checkstack(coroutine, numArgs);

    if (coroutine->m_status == lua_State::RUNNING) {
        hksi_lua_pushstring(state, "cannot resume running coroutine");
        return -1;
    }
    if (coroutine->m_status == lua_State::DEAD_ERROR || (coroutine->m_status == lua_State::NEW && hksi_lua_gettop(coroutine) == 0)) {
        hksi_lua_pushstring(state, "cannot resume a dead coroutine");
        return -1;
    }

    hksi_lua_xmove(state, coroutine, numArgs);
    int status = lua_resume(coroutine, numArgs);
    if (status != 0 && status != LUA_YIELD) {
        hksi_lua_xmove(coroutine, state, 1);
        return -1;
    }

    int numResults = hksi_lua_gettop(coroutine);
    hksi_lua_checkstack(state, numArgs);
    hksi_lua_xmove(coroutine, state, numResults);
    return numResults;
}

static int debug_print(lua_State *state) { return hks_debugprint(state, hksi_lua_gettop(state)); }

CompilerReader::~CompilerReader() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaStateOutFile::LuaStateOutFile() : m_file(0), m_fileOwner(false) {}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

MemoryBuffer::~MemoryBuffer() {
    m_state->m_global->m_memory.release(m_data, m_size, Alloc_Serialize_MemBuffer);
}

netTransport * netTransport::Create(Debugger *debugger, int port, bool isConfigured) {
    void * memory = debugger->Allocate(0, 0, sizeof(netTransportTCPIP));
    if (!memory)
        return 0;
    return new (memory) netTransportTCPIP(debugger, port, isConfigured);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

static void hks_default_luaplus_errorFunc(lua_State *, const char *message) {
    fprintf(stderr, "LuaFunction Error: %s\n", message);
    __debugbreak();
}

void (*g_errorFunction)(lua_State *, const char *) = hks_default_luaplus_errorFunc;

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(lua_State *state) {
    visit_item(state->m_global);
    visit_item(state->m_callStack);
    visit_item(state->m_apistack);
    visit_item(state->pending);
    visit_item(state->globals);
    visit_item(state->m_name);
    visit_item(state->m_next);
}

// The table "arg" with the variable arguments and their number.
void CallStack::createArgTable(lua_State *state, HksClosure *closure, HksObject *destination, HksObject *arguments) {
    int count = m_current->m_numVarargs;
    HashTable * table = HashTable::Create(state, count, 1);
    destination->t = TTABLE;
    destination->v.table = table;
    HksObject countObject;
    countObject.t = TNUMBER;
    countObject.v.number = static_cast<float>(count);
    table->tableInsert(state, &state->m_global->m_staticStringCache.getStringObject(STATIC_STRING_N), &countObject);
    table->arrayInserts(state, 1, count, arguments);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hkss_stringPrintVector(char *buffer, unsigned __int64 size, const char *format, char *args) {
    int length = _vsnprintf_s(buffer, size, _TRUNCATE, format, args);
    if (length == -1)
        length = static_cast<int>(size) - 1;
    buffer[size - 1] = 0;
    return length;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void MemoryManager::shutdown() {
    m_state = 0;
    ChunkHeader * next = m_allocationList.getStart();
    while (next) {
        ChunkHeader * chunk = next;
        next = next->getNext();
        SweepChunk(chunk);
    }
    next = m_sweepList.getStart();
    while (next) {
        ChunkHeader * chunk = next;
        next = next->getNext();
        SweepChunk(chunk);
    }
    m_allocationList.clearList();
    m_sweepList.clearList();
    m_lastKeptChunk = 0;
}

void HksCharacterBuffer::reset() {
    m_dataLen = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static HksFile * allocateFile(lua_Alloc allocator, void *userData) {
    lua_Alloc function = allocator ? allocator : hks_defaultAllocator;
    HksFile * file = function ? static_cast<HksFile *>(function(userData, 0, 0, sizeof(HksFile))) : 0;
    if (file) {
        file->m_allocator = function;
        file->m_allocatorUD = userData;
    }
    return file;
}

static inline unsigned __int64 bufferSpaceLeft(luaL_Buffer *buffer) {
    return buffer->buffer + sizeof(buffer->buffer) - buffer->p;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int same_char(char a, char b) {
    if (as_lower(a) == as_lower(b))
        return 1;
    if (a == '\\' && b == '/')
        return 1;
    if (a == '/' && b == '\\')
        return 1;
    return 0;
}

void CompilerReader::advance() {
    unsigned __int64 uiValue;
    const char *pValue = m_reader(m_state, m_userData, &uiValue);
    if (pValue && uiValue != 0) {
        m_bytesRemaining = uiValue;
        m_bufferPos = pValue;
        m_lastByte = m_currentByte;
        m_currentByte = *pValue;
    } else {
        m_streamState = STREAM_END;
        m_bytesRemaining = 0;
        m_lastByte = m_currentByte;
        m_currentByte = 0;
    }
}

void Serializer::unpersistNext() {
    int tag = readInt();
    hksi_luaL_checkstack(m_state, 5, 0);
    switch (tag) {
    case SERIALIZER_REFERENCE:
        unpersistReference();
        break;
    case SERIALIZER_PERMANENT:
        unpersistNext();
        hksi_lua_gettable(m_state, 1);
        break;
    case SERIALIZER_CALL:
        unpersistNext();
        readInt();
        hksi_lua_call(m_state, 0, 1);
        break;
    case LUA_TNIL:
        unpersistNil();
        break;
    case LUA_TBOOLEAN:
        unpersistBoolean();
        break;
    case LUA_TLIGHTUSERDATA:
        unpersistLightUserData();
        break;
    case LUA_TNUMBER:
        unpersistNumber();
        break;
    case LUA_TSTRING:
        unpersistString();
        break;
    case LUA_TTABLE:
        unpersistTable();
        break;
    case LUA_TFUNCTION:
        unpersistFunction();
        break;
    case LUA_TUSERDATA:
        unpersistUserdata();
        break;
    case LUA_TTHREAD:
        unpersistThread();
        break;
    default:
        hksi_luaL_error(m_state, "Error parsing file");
        break;
    }
}

// What the compiler knows of a slot without a type: nothing.
inline HksObjectType getKnownType(const StructSlot *slot) {
    const HksObjectType type = slot->getType();
    return type == TNIL ? TNONE : type;
}

void CodeGenerator::onDefstruct(InternString * name) {
    if (m_settings.isEmitStruct()) {
        if (StructUtil::resolveType(name) != TNONE)
            signalError("Cannot use '%s' as a structure name.", name);
        new (&m_structProto) StructProto(m_state, name);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaStateOutFile::LuaStateOutFile(lua_State *apLua_State, const char *apString) : m_file(0), m_fileOwner(false) {
    LuaStateOutFile::Open(apLua_State, apString);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int netTransportTCPIP::setBlocking() {
    u_long mode = 0;
    return ioctlsocket(m_sock, FIONBIO, &mode);
}

static int debug_c_breakpoint(lua_State *state) {
    __debugbreak();
    return 0;
}

void HeapVisualizer::print_object_start(void *apBuffer, const char *apString) {
    write("\t<object address=\"%p\" type=\"%s\" >\n", apBuffer, apString);
}

inline FrequencyProfiler::FrequencyProfiler(const char *name) : IProfiler(name), m_freq(0) {}

static int struct_name(lua_State *state) {
    luaL_checktype(state, 1, TSTRUCT);
    state->m_apistack.base->v.str = state->m_apistack.base->v.tstruct->getProto()->getName();
    state->m_apistack.base->t = TSTRING;
    return 1;
}

// Gets the header, the hash part and the array part of a table: either all of them or none.
void getTableMemory(lua_State *state, unsigned __int64 headerSize, unsigned __int64 hashSize, unsigned __int64 arraySize, void ** memory) {
    HksGlobal * global = state->m_global;
    unsigned __int64 size = headerSize + hashSize + arraySize;
    global->m_collector.checkStep(state, 3);
    for (;;) {
        for (int i = 0; i < 3; ++i) {
            memory[0] = global->m_memory.allocate(headerSize, Alloc_Table_Hdr);
            int succeeded = 1;
            succeeded &= memory[0] != 0;
            if (hashSize) {
                memory[1] = global->m_memory.allocateNoHeader(hashSize, Alloc_Table_Hash);
                succeeded &= memory[1] != 0;
            }
            if (arraySize) {
                memory[2] = global->m_memory.allocateNoHeader(arraySize, Alloc_Table_Array);
                succeeded &= memory[2] != 0;
            }
            if (succeeded)
                return;

            // The header is already in the collector's list, which frees it.
            if (memory[0]) {
                memset(static_cast<char *>(memory[0]) + sizeof(ChunkHeader), 0, headerSize - sizeof(ChunkHeader));
                static_cast<ChunkHeader *>(memory[0])->setWhite();
                memory[0] = 0;
            }
            if (memory[1]) {
                freeMemoryNoHeader(state, memory[1], hashSize, Alloc_Table_Hash);
                memory[1] = 0;
            }
            if (memory[2]) {
                freeMemoryNoHeader(state, memory[2], arraySize, Alloc_Table_Array);
                memory[2] = 0;
            }
            state->m_global->m_collector.stepNonIncremental(state, GC_CALL_EMERGENCY);
        }
        OutOfMemoryError(state, size);
    }
}

DebugInstance::DebugInstance(Debugger *apDebugger, lua_State *apLua_State) : m_savedObjects(-2), m_activeState(0),
                             m_mainState(apLua_State), m_owner(apDebugger), m_DebuggerLevel(0), stored_Hook_level(-2), m_clearHook(false),
                             stored_Hook_return_addr(0), m_debugStepLastLine(-1), runtimeProfileSendBufferWritePosition(0) {
    hksi_lua_createtable(apLua_State, 0, 1);
    m_keepAliveObjects = hksi_luaL_ref(apLua_State, -10000);
}

static int compiler_settings(lua_State *state) {
    static const char * options[] = {"emit_struct", "global_memoization", "read_bytecode_inplace", "read_bytecode_ref", "read_bytecode_normal", 0};
    static const char * values[] = {"disable", "enable", 0};
    int option = luaL_checkoption(state, 1, 0, options);
    int value = luaL_checkoption(state, 2, 0, values);
    if (static_cast<unsigned int>(option - 2) > 2) {
        switch (option) {
        case 0:
            state->m_global->m_compilerSettings.setEmitStruct(value);
            break;
        case 1:
            state->m_global->m_compilerSettings.setGlobalMemoization(value);
            break;
        case 2:
            state->m_global->m_compilerSettings.setBytecodeSharingFormat(HksCompilerSettings::BYTECODE_INPLACE);
            break;
        case 3:
            state->m_global->m_compilerSettings.setBytecodeSharingFormat(HksCompilerSettings::BYTECODE_REFERENCED);
            break;
        case 4:
            state->m_global->m_compilerSettings.setBytecodeSharingFormat(HksCompilerSettings::BYTECODE_DEFAULT);
            break;
        }
        return 0;
    }
    return luaL_error(state, "Attempt to change bytecode sharing settings but bytecode sharing is not enabled in this build");
}

}}  // namespace hkbInternal::hks

void *hkbLuaBase::openLua() {
    hkbInternal::HksStateSettings kHksStateSettings;
    kHksStateSettings.m_allocator = hkLuaMemoryCallback;
    return hkbInternal::hks_newstate(kHksStateSettings);
}

namespace hkbInternal { namespace hks {

void MemoryBuffer::grow() {
    unsigned __int64 uiValue = m_size + m_size;
    void *pMemoryNoHeader = getMemoryNoHeader(m_state, uiValue, Alloc_Serialize_MemBuffer);
    memcpy(pMemoryNoHeader, m_data, m_size);
    m_state->m_global->m_memory.release(m_data, m_size, Alloc_Serialize_MemBuffer);
    m_data = static_cast<char *>(pMemoryNoHeader);
    m_size = uiValue;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void ReportError(lua_State *state) { g_errorFunction(state, lua_tostring(state, -1)); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

// Closes the upvalues of the stack from this place on.
void closePendingUpvalues(lua_State *state, HksObject *base) {
    UpValue * upvalue = state->pending;
    UpValue * previous = upvalue;
    while (upvalue) {
        if (upvalue->loc >= base) {
            upvalue->close(state);
            if (upvalue == state->pending)
                state->pending = previous = state->pending->m_next;
            else
                previous->m_next = upvalue->m_next;
        } else {
            previous = upvalue;
        }
        upvalue = upvalue->m_next;
    }
}

// Returns whether the buffer could still grow.
int HksCharacterBuffer::push(char character) {
    if (m_dataLen >= m_bufferSize) {
        unsigned __int64 newSize = m_bufferSize * 2;
        char * buffer = static_cast<char *>(getMemoryNoHeader(m_state, newSize, Alloc_CharacterBuffer));
        if (!buffer)
            return 0;
        memcpy(buffer, m_buffer, m_bufferSize);
        freeMemoryNoHeader(m_state, m_buffer, m_bufferSize, Alloc_CharacterBuffer);
        m_buffer = buffer;
        m_bufferSize = newSize;
    }
    m_buffer[m_dataLen] = character;
    ++m_dataLen;
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_hks_debugprint(lua_State *state, int count) {
    hksi_lua_settop(state, hksi_lua_gettop(state) - count);
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaState::CreateThread(LuaState *parent) {
    lua_State * state = parent->GetCState();
    lua_State * thread = lua_newthread(state);
    lua_xmove(state, thread, 1);
    LuaObject result(CastState(thread), -1);
    lua_pop(thread, 1);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static __forceinline void * GET_MEMORY(lua_State *state, char ** memory, unsigned __int64 size) {
    char * place = *memory;
    *memory = place + size;
    return place;
}

void FrequencyProfiler::profile(lua_State *apLua_State, const HksObject *apHksObject, HksObject *apHksObject2, unsigned int auiValue) {
    ++m_freq;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaStateOutFile::~LuaStateOutFile() {
    LuaStateOutFile::Close();
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

Parser::Parser(lua_State *apLua_State, CompilerLexer *apCompilerLexer, CompilerParseAcceptor *apCompilerParseAcceptor,
               CompilerStateInterface *apCompilerStateInterface) : m_state(apLua_State), m_compilerState(apCompilerStateInterface),
               m_lexer(apCompilerLexer), m_acceptor(apCompilerParseAcceptor), m_numLevels(0), m_internedSource(0) {}

const char * StructSlot::getUserFriendlyName() const {
    switch (m_specialSlot) {
    case HKS_SLOT_NORMAL:
        return m_name->getData();
    case HKS_SLOT_META:
        return "meta";
    case HKS_SLOT_BACKING:
        return "proxytable";
    case HKS_SLOT_PADDING:
        return "__structure_internals__";
    }
    return 0;
}

netTransport::~netTransport() {
    if (m_recvBuffer)
        m_parent->Allocate(m_recvBuffer, m_recvBufferSize, 0);
}

void HeapVisualizer::print_field_link(int aiValue, void *apBuffer, bool abValue) {
    write("\t\t<link field=\"%d\" destination=\"%p\" weak=\"%s\" />\n", aiValue, apBuffer, abValue ? "true" : "false");
}

void SimpleCompilerState::signalError(const char *message, const CompilerToken &token) {
    hksi_lua_checkstack(m_state, 4);
    lua_Debug record;
    record.source = getSourceName()->getData();
    fillInShortSource(record.short_src, sizeof(record.short_src), record.source);
    hksi_lua_pushfstring(m_state, "%s:%d: %s", record.short_src, getCurrentLine(), message);
    if (token.getId() > 0) {
        hksi_lua_pushlstring(m_state, " near '", 7);
        pushTokenText(token);
        hksi_lua_pushlstring(m_state, "'", 1);
        hksi_lua_concat(m_state, 4);
    }
    hksi_hks_error(m_state, LUA_ERRSYNTAX);
}

HksObject HKS_METATABLE_GET(const lua_State *state, HashTable *metatable, Metamethod method) {
    return metatable->getByString(state->m_global->m_staticStringCache.getRegister(method));
}

WithBalancedStack::WithBalancedStack(lua_State *state) : m_state(state), m_top(hksi_lua_gettop(state)) {
    m_error = state->m_error;
    state->m_error = HKS_NO_ERROR;
}

bool Breakpoint::SameFileAs(const char *file) const {
    if (*file == '@')
        ++file;
    const char * own = m_file;
    while (same_char(*own, *file)) {
        if (*own == '\0')
            return true;
        ++own;
        ++file;
    }
    return false;
}

static int debug_setfenv(lua_State *state) {
    if (hksi_lua_gettop(state) < 2)
        return 0;
    luaL_checktype(state, -1, LUA_TTABLE);
    int none;
    const HksObject * object = indexToHksObjectSafe(state, -2, none);
    int result = !none ? hks_obj_setfenv(state, object, state->m_apistack.top - 1) : 0;
    hksi_lua_pop(state, 1);
    return result != 0;
}

static int math_abs(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, fabsf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void * hks_defaultAllocator(void *data, void *memory, unsigned __int64 oldSize, unsigned __int64 newSize) {
    void * newMemory = 0;
    if (newSize) {
        newMemory = _aligned_malloc(newSize, 16);
        if (memory)
            memcpy(newMemory, memory, oldSize);
    }
    if (memory)
        _aligned_free(memory);
    return newMemory;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

void ReportBadArgument(lua_State *state, int narg) {
    lua_pushfstring(state, "bad argument #%d", narg);
    ReportStackTrace(state, lua_tostring(state, -1));
    lua_pop(state, 1);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(UpValue *apUpValue) {
    HksObject *pLoc = apUpValue->loc;
    if (pLoc == &apUpValue->m_storage) {
        target(*pLoc);
        pre(*pLoc);
        visit_children(*pLoc);
        post(*pLoc);
    }
}

void netTransport::Destroy(netTransport *transport) {
    transport->~netTransport();
    transport->m_parent->Allocate(transport, sizeof(netTransportTCPIP), 0);
}

InternString *InternString::getStringMemory(lua_State *apLua_State, unsigned __int64 aiValue) {
    return static_cast<InternString *>(getMemoryNoSweep(apLua_State, aiValue + 27, Alloc_String));
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static void hksi_bufferToStack(luaL_Buffer *buffer) {
    if (buffer->lvl > 1) {
        lua_State * state = buffer->L;
        int count = 1;
        unsigned __int64 total = hksi_lua_objlen(state, -1);
        do {
            unsigned __int64 length = hksi_lua_objlen(state, -count - 1);
            if (buffer->lvl - count + 1 < 10 && total <= length)
                break;
            total += length;
            ++count;
        } while (count < buffer->lvl);
        hksi_lua_concat(state, count);
        buffer->lvl += 1 - count;
    }

    hksi_lua_pushlstring(buffer->L, buffer->buffer, buffer->p - buffer->buffer);
    ++buffer->lvl;
    buffer->p = buffer->buffer;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

Parser::~Parser() {}

BytecodeReader::Reader::Reader(lua_State *apLua_State, const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer,
                               const char *apString, unsigned __int64 aiValue) : m_owner(0), m_state(apLua_State), m_reader(apValue),
                               m_readerData(apBuffer), m_bytesRemaining(aiValue), m_bufferPos(apString), m_streamState(STREAM_OK),
                               m_sizeTSize(0), m_stringbuffer(0), m_stringbuffersize(0), m_offset(0) {}

CodeGenerator::CodeGenerator(lua_State *state, CompilerStateInterface *stateInterface, const HksCompilerSettings &settings)
    : m_state(state), m_stateInterface(stateInterface), m_settings(settings), m_tableConstructors(state), m_functionNameStack(m_state), m_fungenStack(m_state),
      m_parseResult(0), m_mkStructProto(0) {
    m_next = static_cast<CodeGenerator *>(state->m_global->m_collector.m_compiler);
    state->m_global->m_collector.m_compiler = this;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

bool LuaStateOutFile::Open(lua_State *state, const char *name) {
    Close();
    void * allocatorData;
    lua_Alloc allocator = lua_getallocf(state, &allocatorData);
    m_file = hksf_fopen(name, "wb", allocator, allocatorData);
    return m_file != 0;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

static int hksDefaultErrorFunction(const char *file, int line, const char *function, unsigned int id, const char *condition, const char *message) {
    printf("Havok Script Assertion [r $build] 0x%08X failed:\n\tAssertion (%s) failed\n\tin %s() : \"%s\"\n\tat %s(%d)\n", id, condition, function, message, file, line);
    return 1;
}
int (*hksErrorFunction)(const char *, const int, const char *, const unsigned int, const char *, const char *) = hksDefaultErrorFunction;

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int table_foreach(lua_State *state) {
    luaL_checktype(state, 1, LUA_TTABLE);
    luaL_checktype(state, 2, LUA_TFUNCTION);
    hksi_lua_settop(state, 2);
    hksi_lua_pushnil(state);
    while (hksi_lua_next(state, 1)) {
        hksi_lua_pushvalue(state, 2);
        hksi_lua_pushvalue(state, -3);
        hksi_lua_pushvalue(state, -3);
        lua_call(state, 2, 1);
        if (!hksi_lua_isnil(state, -1))
            return 1;
        hksi_lua_settop(state, -3);
    }
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::RemoveFromLinkedList() {
    if (!m_state)
        return;
    if (!m_prev)
        GetCState()->m_global->m_luaplusObjectList = m_next;
    else
        m_prev->m_next = m_next;
    if (m_next)
        m_next->m_prev = m_prev;
    m_state = 0;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

DebugInstance::~DebugInstance() {
    if (m_mainState)
        hksi_luaL_unref(m_mainState, -10000, m_keepAliveObjects);
}

WithBalancedStack::~WithBalancedStack() {
    if (m_state->m_error != HKS_THROWING_ERROR)
        m_state->m_error = m_error;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

template <int BARRIER>
void _hks_obj_rawsetslot_assignment(lua_State *state, StructInst *instance, const HksObject *value, unsigned int slotIndex, const char *name, unsigned int posIndex) {
    const StructSlot * slot = instance->getProto()->getSlot(slotIndex);
    if (!slot->checkAssignmentType(value))
        StructUtil::throwTypeError(state, slot, value, "Assignment check in hks_rawsetslot failed:");
    instance->setHksObjectPosOffset<BARRIER>(state, posIndex, value);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void HeapVisualizer::print_link(void *apBuffer, const char *apString) {
    write("\t\t<link destination=\"%p\" label=\"%s\" />\n", apBuffer, apString);
}

HksObject HKS_METATABLE_GET(const lua_State *state, StructInst *metatable, Metamethod method) {
    return metatable->getByString(state->m_global->m_staticStringCache.getRegister(method));
}

__forceinline Debugger_manageEntryPC::~Debugger_manageEntryPC() {
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

int os_execute(lua_State *state) {
    const char * command = luaL_optlstring(state, 1, 0, 0);
    hksi_lua_pushinteger(state, system(command));
    return 1;
}

void FrequencyProfiler::dump(lua_State *state, void (*log)(lua_State *, const char *, ...)) { log(state, "[%10llu] %s\n", m_freq, m_opcodeName); }

void Parser::signalError(const char *apString) {
    m_compilerState->signalError(apString);
}

BytecodeReader::Reader::~Reader() {
    if (m_stringbuffer)
        m_state->m_global->m_memory.release(m_stringbuffer, m_stringbuffersize, Alloc_ByteCodeReader_Data);
}

static int math_acos(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, acosf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void ReportStackTrace(lua_State *state, const char *message) {
    lua_checkstack(state, 1);
    hks_traceback(state, state, 0, 10);
    printf("%s\n%s\n", message, lua_tostring(state, -1));
    lua_pop(state, 1);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

static int bindImpl(unsigned __int64 socket, int port) {
    sockaddr_in address;
    address.sin_port = htons(static_cast<unsigned short>(port));
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_family = AF_INET;
    return bind(socket, reinterpret_cast<const sockaddr *>(&address), sizeof(address));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onDefstructBacktable() {
    if (m_settings.isEmitStruct() != 0) {
        if (m_structProto.hasBacking() == 0)
            m_structProto.enableBacking();
        else
            signalError("Duplicate 'proxytable' slot definition.");
    }
}

inline StringReader::StringReader(lua_State *state) : m_state(state) {
    const char * string = luaL_checklstring(state, -1, &m_dataSize);
    m_size = m_dataSize;
    m_data = static_cast<char *>(getMemoryNoHeader(m_state, m_dataSize, Alloc_Serialize_StringReader));
    memcpy(m_data, string, m_size);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaState::Destroy(LuaState *apLuaState) {
    lua_close(reinterpret_cast<lua_State *>(apLuaState));
}

}}  // namespace hkbInternal::LuaPlus

bool hkbLuaBase::initDebugger(void *apBuffer, int aiValue) {
    return false;
}

namespace hkbInternal {

int hks_debugprint(lua_State *apLua_State, int aiValue) {
    return hksi_hks_debugprint(apLua_State, aiValue);
}

static void deleteFile(HksFile *file) {
    file->m_allocator(file->m_allocatorUD, file, sizeof(HksFile), 0);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void HeapVisualizer::print_label(const char *label) {
    char source[512];
    fillInShortSource(source, sizeof(source), label);
    write(source);
}

// Skips the next token if it is the one that is asked for.
static __forceinline int testNext(CompilerLexer *lexer, int id) {
    if (lexer->getCurrentToken() != id)
        return 0;
    lexer->readToken();
    return 1;
}

void Parser::signalTokenExpectedError(const int id) {
    char token[128];
    char message[128];
    CompilerToken(id).toString(token, sizeof(token));
    hkss_stringPrint(message, sizeof(message), "%s expected", token);
    signalError(message);
}

netTransport::netTransport(Debugger *apDebugger) : m_parent(apDebugger), m_status(NOT_SETUP), m_recvBuffer(0), m_recvBufferSize(0) {}

static void metamethodIndexError(lua_State *state, int type) { hksi_luaL_error(state, "attempt to index a %s value", hksi_lua_typename(state, type)); }

unsigned __int64 FrequencyProfiler::opcodeFrequency() const {
    return m_freq;
}

void debug_hook_call(lua_State *state, int event, const hksInstruction *pc, int line) {
    lua_Debug record;
    LOCKHOOK(state);
    hksi_lua_getstack(state, 0, &record);
    record.event = event;
    record.currentline = line;
    state->m_callStack.beginCHook(pc);
    __int64 top = state->m_apistack.top - state->m_apistack.bottom;
    hksi_lua_checkstack(state, 20);
    state->m_debugHook.m_callback(state, &record);
    state->m_apistack.top = state->m_apistack.bottom + top;
    state->m_callStack.endCHook();
    UNLOCKHOOK(state);
}

// The debugger is seen by the script as a hook that was called at this instruction.
void DebugInstance::SaveStateForDebugging(lua_State *state, const hksInstruction *pc) {
    CallStack & callStack = state->m_callStack;
    if (callStack.m_hook_level != -2) {
        stored_Hook_return_addr = callStack.m_hook_return_addr;
        stored_Hook_level = callStack.m_hook_level;
        callStack.endCHook();
    }
    if (!state->m_debugHook.m_inuse) {
        m_clearHook = true;
        state->m_debugHook.m_inuse = true;
    }
    if (!pc) {
        int level = callStack.getLevel();
        if (level > -1)
            pc = callStack.getPC(state, level);
    }
    callStack.beginCHook(pc);
    ++m_DebuggerLevel;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char * hksi_hks_structname(lua_State *state, int index) {
    if (hksi_lua_type(state, index) != TSTRUCT)
        hksi_luaL_error(state, "Object at index %i isn't a structure", index);
    const HksObject * object = index > 0 ? state->m_apistack.base - 1 + index : &state->m_apistack.top[index];
    return object->v.tstruct->getProto()->getName()->getData();
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

Preprocessor::Preprocessor(lua_State *state, CompilerParseAcceptor *nextAcceptor, const HksCompilerSettings *settings, CompilerStateInterface *stateInterface)
    : m_state(state), m_stateInterface(stateInterface), m_nextAcceptor(nextAcceptor), m_stateProxy(state, stateInterface), m_stripNames(0), m_stripNamesSize(0), m_currentlyDispatchingAction(0), m_statements(state) {
    m_stateProxy.setOwner(this);
    const unsigned __int64 count = settings->getStripSize();
    m_stripNamesSize = count;
    if (count) {
        m_stripNames = static_cast<InternString **>(getMemoryNoHeader(state, count * sizeof(InternString *), Alloc_Compiler_Preprocessor));
        for (unsigned __int64 i = 0; i < count; ++i) {
            m_stripNames[i] = intern_stringPinned(state, settings->getStrip()[i], strlen(settings->getStrip()[i]));
        }
    }
}

static __forceinline InternString * create_node(lua_State *state, const char *data, unsigned __int64 length, unsigned int hash) {
    InternString * string = InternString::getStringMemory(state, length);
    string->init(length, hash, data);
    return string;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaStateOutFile::Close() {
    if (m_file && m_fileOwner)
        hksf_fclose(m_file, true);
}

LuaState::LuaState(lua_State *apLua_State) {}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int stringToNumber(const char *string, unsigned __int64 length, float &value) {
    char * end;
    value = static_cast<float>(strtod(string, &end));
    if (string == end)
        return 0;
    if (*end == 'x' || *end == 'X')
        value = static_cast<float>(strtoul(string, &end, 16));
    while (isspace(static_cast<unsigned char>(*end)))
        ++end;
    return string + length == end;
}

static int math_asin(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, asinf(x));
    return 1;
}

static int profile_tick(lua_State *state) { return luaL_error(state, "profile.tick() has been deprecated. Please call hks_tick() from C instead."); }

void *BytecodeReader::Reader::getNextReadPos() {
    if (m_bytesRemaining > 0)
        return const_cast<char *>(m_bufferPos);
    getMore();
    if (m_streamState == STREAM_END) {
        signalError("unexpected end");
        return 0;
    }
    return const_cast<char *>(m_bufferPos);
}

void Visitor::visit_children(InternString *apInternString) {}

void netTransport::packetHeader::checkSentinel() {}

HksObject * non_function_call(lua_State *state, HksObject *function, HksObject *top) {
    if (stateCheckStackPtr(state, top + 1)) {
        __int64 topOffset = top - state->m_apistack.bottom;
        __int64 functionOffset = function - state->m_apistack.bottom;
        state->m_callStack.growApiStack(state, 1);
        top = state->m_apistack.bottom + topOffset;
        function = state->m_apistack.bottom + functionOffset;
    }
    for (HksObject * object = top - 1; object >= function; --object)
        object[1] = object[0];
    ++top;

    Metatable * metatable = getmetatable(state, function);
    if (metatable) {
        HksObject handler = HKS_METATABLE_GET(state, metatable, M_CALL);
        if (RegType(handler) != TNIL)
            *function = handler;
    }
    return top;
}

void FrequencyProfiler::destroy(lua_State *apLua_State) {}

char CompilerReader::getNext() {
    ++m_bufferPos;
    --m_bytesRemaining;
    char cCurrentByte = m_currentByte;
    if (m_bytesRemaining == 0) {
        advance();
    } else {
        m_lastByte = cCurrentByte;
        m_currentByte = *m_bufferPos;
    }
    return cCurrentByte;
}

void Debugger::Init(void *(*apValue)(void *, void *, unsigned __int64, unsigned __int64), void *apBuffer) {
    m_allocatorFunction = apValue;
    m_allocatorUserData = apBuffer;
    m_targetCallstackLevel = -1;
    m_head = 0;
    m_targetState = 0;
    m_lastTime = 0;
    m_allocated = 0;
    m_runMode = RUN_CONTINUE;
    m_ToggleProfile = 0;
    m_entryPC = 0;
    m_profilerState = 0;
    m_breakpoints.Init(this);
    memset(m_stackLevelLineNumTracking, 0, 256);
}

void HksCharacterBuffer::pop() {
    --m_dataLen;
}

HeapVisualizer::HeapVisualizer(lua_State *state, const char *name) : Visitor(state), m_root(state) {
    void * allocatorData;
    lua_Alloc allocator = hksi_lua_getallocf(state, &allocatorData);
    m_file = hksf_fopen(name, "w", allocator, allocatorData);
    if (!m_file) {
        hksi_luaL_error(m_root, "Error opening %s in HeapVisualizer", name);
        return;
    }
    write("<havokscriptheap>\n");
    visit(m_root);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaState::~LuaState() {}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hkss_stringPrint(char *buffer, unsigned __int64 size, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int length = _vsnprintf_s(buffer, size, _TRUNCATE, format, args);
    va_end(args);
    if (length < 0)
        return static_cast<int>(size);
    return length;
}

lua_Hook hksi_lua_gethook(lua_State *state) { return state->m_debugHook.m_callback; }

static int setBuffLenImpl(unsigned __int64 socket, int length) { return setsockopt(socket, SOL_SOCKET, SO_SNDBUF, reinterpret_cast<const char *>(&length), sizeof(length)); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static void createFileHandle(lua_State *state, HksFile *file, int type) {
    io_file_handle * handle = static_cast<io_file_handle *>(lua_newuserdata(state, sizeof(io_file_handle)));
    handle->f = file;
    handle->type = type;
    luaL_getmetatable(state, "FILE*");
    hksi_lua_setmetatable(state, -2);
}

static int profile_stats(lua_State *state) {
    hks_dumpstats(state);
    return 0;
}

void SimpleCompilerState::signalError(const char *message) { signalError(message, getCurrentToken()); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

float hks_obj_tonumber(lua_State *, const HksObject *object) {
    float number;
    return tonumber(object, &number) == 0 ? number : 0.0f;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static __forceinline bool isEqual(const InternString *string, const char *data, unsigned __int64 length, unsigned int hash) {
    if (string->getHash() != hash || string->getLength() != length)
        return false;
    if (length == 0)
        return true;
    unsigned __int64 i = 0;
    do {
        if (string->getHash() != hash || data[i] != string->getData()[i])
            return false;
    } while (++i < length);
    return true;
}

__forceinline InternString * StringTable::findItem(lua_State * state, const char * data, const unsigned __int64 length, const unsigned int hash) {
    unsigned int index = hash;
    for (InternString * string = get(index); string; string = get(++index)) {
        if (isEqual(string, data, length, hash)) {
            state->m_global->m_collector.writeBarrierStringAccess(string);
            return string;
        }
    }
    return 0;
}

static int base_newproxy(lua_State *state) {
    if (hksi_lua_gettop(state) > 0) {
        hksi_lua_settop(state, 1);
        lua_newuserdata(state, 1);
        if (hksi_lua_isboolean(state, 1)) {
            if (hksi_lua_toboolean(state, 1)) {
                lua_createtable(state, 5, 5);
                hksi_lua_setmetatable(state, 2);
            }
        } else if (hksi_lua_isuserdata(state, 1) && hksi_lua_getmetatable(state, 1)) {
            hksi_lua_setmetatable(state, 2);
        }
        hksi_lua_remove(state, 1);
        return 1;
    }
    lua_newuserdata(state, 1);
    return 1;
}

static int debug_setfname(lua_State *state) {
    luaL_checktype(state, 1, LUA_TFUNCTION);
    const char * name = luaL_checklstring(state, 2, 0);
    hksi_lua_pushvalue(state, 1);
    hks_setfname(state, name);
    return 0;
}

static int math_atan(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, atanf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaStateOutFile::Print(const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    hksf_fprintf(m_file, format, arguments);  // should be hksf_vfprint
    va_end(arguments);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

// A node and its three links.
unsigned __int64 HashTable::getHashPartBytes(unsigned int size) { return static_cast<unsigned __int64>(size) * (sizeof(Node) + 3 * sizeof(Node *)); }

// The first slot is used for the prototype itself, the next two for the metatable and the backing table.
StructProto::StructProto(lua_State *state, InternString *name) : m_slotsSize(0), m_hasMeta(0), m_hasBacking(0), m_isForward(0), m_protoIndex(1023), m_name(name) {
    memset(&m_slots[0], 0, sizeof(StructSlot));
    m_slots[0].m_slotPosIndex = 0;
    m_slots[0].m_specialSlot = HKS_SLOT_PADDING;
    m_slots[0].m_name = const_cast<InternString *>(&StaticStringCache::s_strings[STATIC_STRING_STRUCT_DUMMY_NAME]);
    ++m_slotsSize;
    addMeta(state, TNIL, 0);
    addBacking(state);
    m_hasMeta = 0;
    m_hasBacking = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaStackObject LuaState::PushFString(const char *format, ...) {
    va_list args;
    va_start(args, format);
    lua_pushvfstring(GetCState(), format, args);
    va_end(args);
    return LuaStackObject(this, GetTop());
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Parser::skipOptionalToken(int aiValue) {
    CompilerLexer *const pLexer = m_lexer;
    if (pLexer->getCurrentToken().getId() == aiValue)
        pLexer->readToken();
}

// The list is a table of lists, by the number of the line.
Breakpoint * BreakpointList::Find(const char *file, int line) {
    for (Breakpoint * breakpoint = m_list[line % 128]; breakpoint; breakpoint = breakpoint->getNext()) {
        if (line == breakpoint->getLineNumber() && breakpoint->SameFileAs(file))
            return breakpoint;
    }
    return 0;
}

const char *HksCharacterBuffer::getBuffer() const {
    return m_buffer;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *hks_structname(lua_State *apLua_State, int aiValue) {
    return hksi_hks_structname(apLua_State, aiValue);
}

int hksf_patchFilename(char *apString, const char *apString2) {
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

template <class T>
__forceinline T endianSwap(T value) {
    endianSwap(reinterpret_cast<char *>(&value), sizeof(value));
    return value;
}

inline StringReader::~StringReader() { freeMemoryNoHeader(m_state, m_data, m_dataSize, Alloc_Serialize_StringReader); }

int os_getenv(lua_State *state) {
    char * value = 0;
    _dupenv_s(&value, 0, luaL_checklstring(state, 1, 0));
    hksi_lua_pushstring(state, value);
    free(value);
    return 1;
}

unsigned int SimpleCompilerState::getCurrentLine() {
    return m_lexer->getLineNumber();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_Hook lua_gethook(lua_State *state) { return hksi_lua_gethook(state); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int profile_memorystats(lua_State *state) {
    const char * name = luaL_checklstring(state, 1, 0);
    hks_memorystats(state, name);
    return 0;
}

static int table_foreachi(lua_State *state) {
    luaL_checktype(state, 1, LUA_TTABLE);
    luaL_checktype(state, 2, LUA_TFUNCTION);
    hksi_lua_settop(state, 2);
    int size = static_cast<int>(hksi_lua_objlen(state, 1));
    for (int i = 1; i <= size; ++i) {
        hksi_lua_pushvalue(state, 2);
        hksi_lua_pushinteger(state, i);
        hksi_lua_rawgeti(state, 1, i);
        lua_call(state, 2, 1);
        if (!hksi_lua_isnil(state, -1))
            return 1;
        hksi_lua_settop(state, -2);
    }
    return 0;
}

void CodeGenerator::onDefstructMetaslot(InternString *typeName) {
    if (!m_settings.isEmitStruct())
        return;
    if (m_structProto.hasMeta())
        signalError("Duplicate 'meta' slot definition.");
    HksObjectType type = StructUtil::resolveType(typeName);
    if (type != TNONE) {
        if (type == TANY)
            type = TNIL;
        else if (type != TTABLE)
            signalError("Invalid type name '%s' for meta slot. Must be a object/table/structure name.", typeName);
        m_structProto.enableMeta(type);
    } else {
        const StructProto * proto = StructUtil::findProto(m_state, typeName);
        if (!proto) {
            if (typeName == m_structProto.getName())
                proto = &m_structProto;
            else
                signalError("Undefined structure type '%s' in slot definition.", typeName);
        }
        m_structProto.enableMeta(proto);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_rawsetslot_assignment(lua_State *state, StructInst *instance, const HksObject *value, unsigned int slotIndex, const char *name, unsigned int posIndex) {
    _hks_obj_rawsetslot_assignment<1>(state, instance, value, slotIndex, name, posIndex);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline GettableProfiler::NodeC::NodeC() {
    for (int i = 0; i < 14; ++i)
        m_freq[i] = 0;
}

int HksGcWeights::calculateScale() {
    return (m_removeString + m_finalizeUserdataNoMM + m_finalizeUserdataGcMM + m_cleanCoroutine + m_removeWeak + m_markObject + m_traverseString + m_traverseUserdata + m_traverseCoroutine + m_traverseWeakTable + m_freeChunk + m_sweepTraverse) / 51;
}

static int math_atan2(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    float y = luaL_checknumber(state, 2);
    hksi_lua_pushnumber(state, atan2f(x, y));
    return 1;
}

unsigned __int64 HksCharacterBuffer::getDataLen() const {
    return m_dataLen;
}

InternString * SimpleCompilerState::getSourceName() {
    if (!m_internedSourceName)
        m_internedSourceName = intern_stringPinned(m_state, m_lexer->getSourceName(), strlen(m_lexer->getSourceName()));
    return m_internedSourceName;
}

const hksInstruction *getNextInstruction(const Method *apMethod, const hksInstruction *apHksInstruction, unsigned __int64 aiValue) {
    return &apHksInstruction[aiValue];
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::ChangeState(LuaState *apLuaState) {
    if (apLuaState != m_state) {
        RemoveFromLinkedList();
        AddToLinkedList(apLuaState);
    }
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

HksFile * hksf_fopen(const char *fileName, const char *mode, lua_Alloc allocator, void *userData) {
    FILE * handle = _fsopen(fileName, mode, _SH_DENYNO);
    if (handle) {
        HksFile * file = allocateFile(allocator, userData);
        file->m_file = reinterpret_cast<_iobuf *>(handle);
        return file;
    }
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

bool LuaStateOutFile::Assign(HksFile *apHksFile) {
    m_file = apHksFile;
    m_fileOwner = false;
    return true;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int debug_getfenv(lua_State *state) {
    if (hksi_lua_gettop(state) < 1)
        return 0;
    hksi_lua_getfenv(state, -1);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int setNoLingerImpl(unsigned __int64 socket) {
    int value = 1;
    return setsockopt(socket, SOL_SOCKET, SO_LINGER, reinterpret_cast<const char *>(&value), sizeof(value));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Parser::checkExpectedToken(int aiValue) {
    checkCurrentToken(aiValue);
    m_lexer->readToken();
}

Preprocessor::~Preprocessor() {
    if (m_stripNames) {
        m_state->m_global->m_memory.release(m_stripNames, m_stripNamesSize << 3, Alloc_Compiler_Preprocessor);
        m_stripNames = 0;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

int LuaState::Equal(const LuaObject &a, const LuaObject &b) {
    a.Push();
    b.Push();
    lua_State * state = a.GetCState();
    int result = lua_equal(state, -2, -1);
    lua_pop(state, 2);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int profile_graphheap(lua_State *state) {
    const char * name = luaL_checklstring(state, 1, 0);
    hks_graphheap(state, name);
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_hks_newstruct(lua_State *state, const char * __restrict name, int id) {
    const StructProto * proto;
    if (id > 0) {
        proto = StructUtil::findProtoSafe(state, id);
        if (!proto) {
            hksi_lua_pushlstring(state, "Invalid structure ID provided.", 30);
            hksi_lua_error(state);
        }
    } else {
        proto = StructUtil::findProto(state, state->m_global->m_stringTable.intern(state, name, strlen(name)));
        if (!proto) {
            hksi_lua_pushfstring(state, "Structure '%s' not defined", name);
            hksi_lua_error(state);
        }
    }
    hksi_hks_createstruct(state, proto);
}

int hksi_lua_gethookcount(lua_State *apLua_State) {
    return apLua_State->m_debugHook.m_count;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int set_garbage_collector_weights(lua_State *state) {
    hksL_checktable(state, -1);
    HksGcWeights weights;
    weights.initialize();
    hksi_lua_pushnil(state);
    if (!hksi_lua_next(state, -2))
        luaL_error(state, "Empty table provided to setgcweights");
    do {
        int option = luaL_checkoption(state, -2, 0, hksGcWeightNames);
        if (!hksi_lua_isnumber(state, -1) || !(hksi_lua_tonumber(state, -1) >= 0.0f))
            luaL_error(state, "The provided weight for %s is not a positive number", hksGcWeightNames[option]);
        weights.*hksGcWeightMembers[option] = hksi_lua_tointeger(state, -1);
        hksi_lua_pop(state, 1);
    } while (hksi_lua_next(state, -2));
    hks_setgcweights(state, weights);
    return 0;
}

void HksCharacterBuffer::setDataLen(unsigned __int64 aiValue) {
    m_dataLen = aiValue;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_obj_isnumber(lua_State *, const HksObject *object) {
    float number;
    return tonumber(object, &number) == 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int coroutine_resume(lua_State *state) {
    lua_State * coroutine = hksi_lua_tothread(state, 1);
    luaL_argcheck(state, coroutine != 0, 1, "a thread expected");
    int numResults = coroutine_resume_helper(state, coroutine, hksi_lua_gettop(state) - 1);
    if (numResults < 0) {
        hksi_lua_pushboolean(state, 0);
        hksi_lua_insert(state, -2);
        return 2;
    }
    hksi_lua_pushboolean(state, 1);
    hksi_lua_insert(state, -1 - numResults);
    return numResults + 1;
}

void *Debugger::Allocate(void *apBuffer, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    m_allocated += aiValue2 - aiValue;
    return m_allocatorFunction(m_allocatorUserData, apBuffer, aiValue, aiValue2);
}

void StaticStringCache::initialize(lua_State *state) {
    for (int i = 0; i < NUM_STATIC_STRINGS; ++i) {
        InternString * string = const_cast<InternString *>(&s_strings[i]);
        m_objects[i].v.str = state->m_global->m_stringTable.const_intern_inplace(state, string, string->getLength());
        m_objects[i].t = TSTRING;
    }
}

void BreakpointList::Add(Breakpoint *breakpoint) {
    int index = breakpoint->getLineNumber() % 128;
    breakpoint->setNext(m_list[index]);
    m_list[index] = breakpoint;
    breakpoint->setDisabled();
    Breakpoint * first = m_first;
    m_first = breakpoint;
    breakpoint->setNextInChain(first);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_rawsetslot_assignment_nogc(lua_State *state, StructInst *instance, const HksObject *value, unsigned int slotIndex, const char *name, unsigned int posIndex) {
    _hks_obj_rawsetslot_assignment<0>(state, instance, value, slotIndex, name, posIndex);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// Gives the whole string at once.
const char * StringReader::Read(lua_State *state, void *data, unsigned __int64 *size) {
    StringReader * reader = static_cast<StringReader *>(data);
    if (!reader->m_size)
        return 0;
    *size = reader->m_size;
    reader->m_size = 0;
    return reader->m_data;
}

HashTable::Node * HashTable::hashPartAllocationToNodes(void *allocation) const { return reinterpret_cast<Node *>(static_cast<Node **>(allocation) + getHashSize() * 3); }

static int math_ceil(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, ceilf(x));
    return 1;
}

void Parser::checkCurrentToken(int aiValue) {
    if (m_lexer->getCurrentToken().getId() != aiValue)
        signalTokenExpectedError(aiValue);
}

// The number of the structure that an instruction or the data behind it refers to, or -1.
static inline int getReferencedPrototype(const hksInstruction *pc) {
    const unsigned __int64 opcode = static_cast<unsigned char>(pc->code >> 25) & 0x7f;
    if (opcode == HKS_OPCODE_NEWSTRUCT)
        return getPrototypeOperand(pc + 1);
    if (opcode == HKS_OPCODE_SETSLOTS)
        return getPrototypeOperand(pc + 1);
    if (opcode == HKS_OPCODE_SETSLOTMT) {
        if (((pc->code >> 21) & 15) != TSTRUCT)
            return -1;
        return getPrototypeOperand(pc + 1);
    }
    if (opcode == HKS_OPCODE_CHECKTYPES || opcode == HKS_OPCODE_CHECKTYPE_D)
        return getPrototypeOperand(pc);
    return -1;
}

void BytecodeWriter::updateReferencedPrototypes(const Method * method) {
    for (const hksInstruction * pc = method->instructions.data; pc < method->instructions.data + method->instructions.size; ++pc) {
        int index = getReferencedPrototype(pc);
        if (index != -1) {
            HksObject key;
            key.t = TLIGHTUSERDATA;
            key.v.ptr = reinterpret_cast<void *>(static_cast<__int64>(index));
            HksObject value;
            value.v.boolean = 1;
            value.t = TBOOLEAN;
            m_prototypesTable->tableInsert(m_state, &key, &value);
            m_seenPrototypes = 1;
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

// Writes a string so that Lua can read it again.
static void luaI_addquotedbinary(LuaStateOutFile &file, const char *string, unsigned __int64 length) {
    file.Print("%c", '"');
    for (; length--; ++string) {
        switch (*string) {
        case '"':
        case '\\':
            file.Print("\\%c", *string);
            break;
        case '\a':
            file.Print("\\a");
            break;
        case '\b':
            file.Print("\\b");
            break;
        case '\f':
            file.Print("\\f");
            break;
        case '\n':
            file.Print("\\n");
            break;
        case '\r':
            file.Print("\\r");
            break;
        case '\t':
            file.Print("\\t");
            break;
        case '\v':
            file.Print("\\v");
            break;
        default:
            if (isprint(static_cast<unsigned char>(*string)))
                file.Print("%c", *string);
            else
                file.Print("\\x%02x", static_cast<unsigned char>(*string));
            break;
        }
    }
    file.Print("%c", '"');
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

HeapVisualizer::~HeapVisualizer() {
    write("</havokscriptheap>\n");
    hksf_fclose(m_file, true);
}

static HksFile * getDefaultFile(lua_State *state, int index) {
    hksi_lua_rawgeti(state, LUA_ENVIRONINDEX, index);
    return static_cast<io_file_handle *>(hksi_lua_touserdata(state, -1))->f;
}

void CompilerReader::skipNext() {
    ++m_bufferPos;
    --m_bytesRemaining;
    const char *pBufferPos = m_bufferPos;
    if (m_bytesRemaining == 0) {
        advance();
    } else {
        m_lastByte = m_currentByte;
        m_currentByte = *pBufferPos;
    }
}

void GettableProfiler::NodeC::inc(unsigned int auiValue) {
    ++m_freq[auiValue];
}

// Compares piece by piece, as the strings may contain zeros.
int compareString(InternString *a, InternString *b) {
    if (a == b)
        return 0;
    const char * left = a->getData();
    const char * right = b->getData();
    unsigned __int64 i = 0;
    unsigned __int64 k = 0;
    int result = strcoll(left, right);
    while (result == 0 && i < a->getLength() && k < b->getLength()) {
        i += strlen(left) + 1;
        k += strlen(right) + 1;
        left = a->getData() + i;
        right = b->getData() + k;
        if (i < a->getLength() && k < b->getLength())
            result = strcoll(left, right);
    }
    if (result != 0)
        return result > 0 ? 1 : -1;
    if (i == k)
        return a->getLength() < b->getLength() ? -1 : 1;
    if (i > k)
        return 1;
    return i < k ? -1 : 0;
}

unsigned int SimpleCompilerState::getLastLine() {
    return m_lexer->getLastLineNumber();
}

void DebugInstance::RestoreStateAfterDebugging(lua_State *state) {
    state->m_callStack.endCHook();
    if (stored_Hook_level != -2) {
        state->m_callStack.m_hook_return_addr = stored_Hook_return_addr;
        state->m_callStack.m_hook_level = stored_Hook_level;
        stored_Hook_level = -2;
        stored_Hook_return_addr = 0;
    }
    if (m_clearHook) {
        m_clearHook = false;
        state->m_debugHook.m_inuse = false;
    }
    hksi_luaL_unref(state, LUA_REGISTRYINDEX, m_savedObjects);
    --m_DebuggerLevel;
    m_savedObjects = LUA_NOREF;
}

void GarbageCollector::decrementCounter(int aiValue) {
    m_stepsLeft -= aiValue;
}

// Without READ the bytes are skipped.
template <int READ>
int BytecodeReader::Reader::readBytes(char *destination, unsigned __int64 size) {
    if (m_bytesRemaining >= size) {
        if (READ)
            memcpy(destination, m_bufferPos, size);
        m_bytesRemaining -= size;
        m_bufferPos += size;
        m_offset += size;
        return 1;
    }
    while (size) {
        unsigned __int64 count = m_bytesRemaining;
        if (count) {
            if (count > size)
                count = size;
            if (READ)
                memcpy(destination, m_bufferPos, count);
            m_bytesRemaining -= count;
            m_bufferPos += count;
            m_offset += count;
            if (READ)
                destination += count;
            size -= count;
            if (!size)
                break;
        }
        getMore();
        if (m_streamState == STREAM_END) {
            signalError("unexpected end");
            return 0;
        }
    }
    return 1;
}

void HksCharacterBuffer::replaceChar(char acValue, char acValue2) {
    for (unsigned __int64 i = 0; i < m_dataLen; ++i) {
        if (m_buffer[i] == acValue)
            m_buffer[i] = acValue2;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject::LuaObject(LuaState *apLuaState) : m_state(0), m_next(0) {
    AddToLinkedList(apLuaState);
    m_object.t = 0;
    m_object.v.native = 0;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int lua_gethookcount(lua_State *apLua_State) {
    return hksi_lua_gethookcount(apLua_State);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Preprocessor::Action::init(Preprocessor::ActionType aeActionType, CompilerStateInterface *apCompilerStateInterface) {
    m_type = aeActionType;
    m_currentLine = apCompilerStateInterface->getCurrentLine();
    m_lastLine = apCompilerStateInterface->getLastLine();
    const CompilerToken &kCurrentToken = apCompilerStateInterface->getCurrentToken();
    m_token = kCurrentToken;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_addchar(luaL_Buffer *buffer, char c) {
    if (bufferSpaceLeft(buffer) < 1)
        hksi_bufferToStack(buffer);
    *buffer->p = c;
    ++buffer->p;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void MemoryManager::releaseAllMethods() {}

inline unsigned __int64 GettableProfiler::NodeC::count() const {
    unsigned __int64 total = 0;
    for (int i = 0; i < 14; ++i)
        total += m_freq[i];
    return total;
}

CodeGenerator::FunctionGenerationState::~FunctionGenerationState() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

int LuaState::LessThan(const LuaObject &a, const LuaObject &b) {
    a.Push();
    b.Push();
    lua_State * state = a.GetCState();
    int result = lua_lessthan(state, -2, -1);
    lua_pop(state, 2);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int math_cos(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, cosf(x));
    return 1;
}

void Debugger::Release() {
    RemoveAllBreakpoints();
}

void GarbageCollector::yield(VisitData_Header *visitData) {
    // The state whose stack was being marked goes to the end of the list.
    lua_State * current = m_currentState;
    if (current) {
        if (current != m_endOfStateStackList) {
            lua_State * first = m_startOfStateStackList;
            m_startOfStateStackList = current->m_nextStateStack;
            current->m_nextStateStack = 0;
            m_endOfStateStackList->m_nextStateStack = first;
            m_endOfStateStackList = m_currentState;
        }
        m_currentState = 0;
    }

    if (visitData) {
        // What is being marked at the moment, from the outermost to the innermost.
        int count = 0;
        VisitData_Header * first = 0;
        VisitData_Header * entry = visitData;
        do {
            VisitData_Header * previous = entry->m_prev;
            entry->m_prev = first;
            first = entry;
            entry = previous;
            ++count;
        } while (entry);

        ResumeData_Entry * resumeData = pushVisitStack(count);
        do {
            *resumeData++ = *reinterpret_cast<ResumeData_Entry *>(&reinterpret_cast<VisitData_Common *>(first)->m_data);
            first = first->m_prev;
        } while (first);
    }
    longjmp(*m_jumpPoint, 1);
}

void HeapVisualizer::pre(lua_State *state) {
    print_object_start(state, "lua_State");
    write("\t\t<name>%s</name>\n", hksi_hks_getname(state));
    print_link(state->m_global->m_registry.v.ptr, "Registry");
    print_link(state->globals.v.ptr, "Global Table");
    int index = 1;
    for (HksObject * object = state->m_apistack.bottom; object < state->m_apistack.top; ++object) {
        if (heavy(*object)) {
            print_field_link(index, object->v.ptr, false);
            ++index;
        }
    }
    write("\t</object>\n");
}

static int os_sleep(lua_State *state) {
    int seconds = luaL_checkinteger(state, 1);
    Sleep(seconds * 1000);
    return 0;
}

// The end of what began in another line: the message names the beginning, too.
void Parser::checkExectedClosing(const int opening, const int closing, const unsigned int line) {
    if (m_lexer->getCurrentToken() != closing) {
        if (m_lexer->getLineNumber() == line) {
            signalTokenExpectedError(closing);
        } else {
            char message[256];
            char openingToken[128];
            char closingToken[128];
            CompilerToken(opening).toString(openingToken, sizeof(openingToken));
            CompilerToken(closing).toString(closingToken, sizeof(closingToken));
            hkss_stringPrint(message, sizeof(message), "%s expected (to close %s at line %i)", closingToken, openingToken, line);
            signalError(message);
        }
    } else {
        m_lexer->readToken();
    }
}

void StringTable::shutdown(lua_State *state) {
    const unsigned int size = getSize();
    for (unsigned int i = 0; i < size; ++i) {
        InternString * string = m_data[i];
        if (string && !string->isStatic())
            freeMemoryNoHeader(state, string, string->getAllocatedSize(), Alloc_String);
    }
    freeMemoryNoHeader(state, m_data, getSize() * sizeof(InternString *), Alloc_String_Table);
}

StructSlot::StructSlot(InternString *name, unsigned short protoIndex, HksObjectType type, unsigned int slotIndex) {
    m_name = name;
    m_protoIndex = protoIndex;
    m_type = static_cast<unsigned char>(type);
    m_slotIndex = static_cast<unsigned char>(slotIndex);
    m_slotPosIndex = static_cast<unsigned char>(static_cast<unsigned __int64>(slotIndex) / 7 * 8 + 1 + static_cast<unsigned __int64>(slotIndex) % 7);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_fprintf(HksFile *file, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int result = vfprintf(reinterpret_cast<FILE *>(file->m_file), format, args);
    va_end(args);
    return result;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

CodeGenerator::~CodeGenerator() { m_state->m_global->m_collector.m_compiler = m_next; }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_obj_lessthan(lua_State *state, const HksObject *a, const HksObject *b) {
    int type = objectType(a);
    if (type != objectType(b) || type == TNIL)
        return 0;
    switch (type) {
    case TNUMBER:
        return a->v.number < b->v.number;
    case TSTRING:
        return compareString(a->v.str, b->v.str) < 0;
    }
    HksObject result = call_meta_two(state, getrelhandler(state, a, b, M_LT, "<"), a, b);
    return hks_obj_toboolean(&result);
}

int hksi_lua_gethookmask(lua_State *apLua_State) {
    return apLua_State->m_debugHook.m_mask;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int write_file(lua_State *state, HksFile *file, int first, int last) {
    unsigned __int64 expected = 0;
    unsigned __int64 written = 0;
    if (!file)
        return luaL_error(state, "can't write to a closed file");

    hksf_clearerr(file);
    for (int i = first; i <= last; ++i) {
        unsigned __int64 length = 0;
        const char * string = luaL_checklstring(state, i, &length);
        expected += length;
        written += hksf_fwrite(string, 1, length, file);
    }

    if (expected == written) {
        hksi_lua_pushboolean(state, 1);
        return 1;
    }
    hksi_lua_pushnil(state);
    pushstrerror(state, 0);
    return 3;
}

void Preprocessor::Action::initBool(ActionType type, CompilerStateInterface *stateInterface, int arg) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgBool.arg1 = arg;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject::LuaObject(LuaState *apLuaState, int aiValue) : m_state(0), m_next(0) {
    AddToLinkedList(apLuaState);
    hks_obj_getstack(reinterpret_cast<lua_State *>(apLuaState), aiValue, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int BreakpointList::RemoveFromList(Breakpoint *apBreakpoint) {
    if (m_first) {
        if (m_first == apBreakpoint) {
            m_first = apBreakpoint->getNextInChain();
            return 1;
        }
        Breakpoint *pFirst = m_first;
        do {
            if (pFirst->getNextInChain() == apBreakpoint) {
                pFirst->setNextInChain(apBreakpoint->getNextInChain());
                return 1;
            }
            pFirst = pFirst->getNextInChain();
        } while (pFirst);
        return 0;
    }
    return 0;
}

}}  // namespace hkbInternal::hks

void hkbLuaBase::closeLuaDebugger(void *apBuffer) {}

namespace hkbInternal { namespace hks {

static int math_cosh(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, coshf(x));
    return 1;
}

static int persist_wrapper(lua_State *state) {
    MemoryBuffer * buffer = static_cast<MemoryBuffer *>(hksi_lua_touserdata(state, 3));
    hksi_lua_pop(state, 1);
    hksL_checktable(state, 1);
    hks_persist(state, MemoryBuffer::Write, buffer);
    buffer->push(state);
    return 1;
}

void * HashTable::hashNodesToAllocation(Node *nodes, unsigned int size) { return reinterpret_cast<Node **>(nodes) - size * 3; }

void Debugger::RemoveAllBreakpoints() {
    m_breakpoints.DeleteAll();
}

void StructProto::addMeta(lua_State *state, HksObjectType type, const StructProto *proto) {
    unsigned short protoIndex = 0;
    if (proto)
        protoIndex = proto->m_protoIndex;
    unsigned int index = addSlotImpl(const_cast<InternString *>(&StaticStringCache::s_strings[STATIC_STRING_STRUCT_META_NAME]), type, protoIndex);
    m_slots[index].m_specialSlot = HKS_SLOT_META;
    m_hasMeta = 1;
}

void Visitor::visit_children(StructInst *instance) {
    const StructProto * proto = instance->getProto();
    for (unsigned __int64 i = 0; i < proto->getSlotsSize(); ++i) {
        const StructSlot * slot = proto->getSlot(static_cast<unsigned char>(i));
        if (!slot->isSpecial()) {
            HksObject value = instance->getAsRegister(slot);
            if (RegType(value) != TNIL) {
                HksObject key;
                key.v.str = slot->getName();
                key.t = TSTRING;
                visit_item(key);
                visit_item(value);
            }
        }
    }
    if (proto->hasBacking()) {
        HashTable * table = instance->getBackTable();
        if (table)
            visit_item(table);
    }
    if (proto->hasMeta())
        visit_item(static_cast<Metatable *>(instance->getValue(proto->getMetaSlot()).ptr));
}

// Returns 1 if there are data or a new client, and -1 after an error.
int netTransportTCPIP::Poll(int milliseconds) {
    unsigned __int64 socket = m_sock;
    m_haveDataOnSock = false;
    timeval timeout;
    timeout.tv_sec = static_cast<int>(milliseconds * 0.001);
    timeout.tv_usec = 1000 * (milliseconds - 1000 * timeout.tv_sec);
    fd_set readable;
    FD_ZERO(&readable);
    fd_set failed;
    FD_ZERO(&failed);
    if (isInvalidSocket(socket))
        return 0;
    FD_SET(socket, &readable);
    FD_SET(socket, &failed);
    if (select(0, &readable, 0, &failed, &timeout) <= 0)
        return 0;
    if (FD_ISSET(m_sock, &readable)) {
        if (m_status == HAVE_CLIENT)
            m_haveDataOnSock = true;
        else
            m_status = NEW_CLIENT;
        return 1;
    }
    if (FD_ISSET(m_sock, &failed)) {
        if (m_status == NO_CLIENT) {
            Shutdown();
            return -1;
        }
        return Disconnect();
    }
    return 0;
}

static int base_setfenv(lua_State *state) {
    luaL_checkany(state, 1);
    luaL_checktype(state, 2, LUA_TTABLE);
    hksi_lua_settop(state, 2);
    if (hksi_lua_type(state, 1) == LUA_TNUMBER) {
        if (hksi_lua_tonumber(state, 1) == 0.0f) {
            hksi_lua_pushthread(state);
            hksi_lua_replace(state, -3);
            hksi_lua_setfenv(state, -2);
            return 0;
        }
        int level = luaL_checkinteger(state, 1);
        luaL_argcheck(state, level >= 0, 1, "level must be non-negative");
        lua_Debug debug;
        if (lua_getstack(state, level, &debug) == 0)
            return luaL_error(state, "Invalid level %d", level);
        lua_getinfo(state, "f", &debug);
        hksi_lua_replace(state, 1);
    }
    hksi_lua_setfenv(state, 1);
    return 1;
}

// The constants of a function are in a table as well, from the constant to its index. The stack keeps the table from the garbage collector.
void CodeGenerator::FunctionGenerationState::pushConstantsHash() {
    hksi_lua_checkstack(m_state, 1);
    hksi_lua_createtable(m_state, 0, 16);
    m_constantsHash = static_cast<HashTable *>(const_cast<void *>(hksi_lua_topointer(m_state, -1)));
}

char CompilerReader::peekNext() const {
    return *m_bufferPos;
}

static HksObject getBinaryHandler(lua_State *state, const HksObject *object, Metamethod method) {
    Metatable * metatable = getmetatable(state, object);
    if (!metatable)
        return NilValue;
    return HKS_METATABLE_GET(state, metatable, method);
}

static int table_insert(lua_State *state) {
    int numArgs = hksi_lua_gettop(state);
    hksL_checktable(state, 1);
    int size = static_cast<int>(hksi_lua_objlen(state, 1));
    int position;

    if (numArgs == 2) {
        position = size + 1;
    } else if (numArgs > 2) {
        position = luaL_checkinteger(state, 2);
        hksi_lua_settop(state, 3);
    } else {
        return luaL_error(state, "inserted value must be specified");
    }

    for (int i = size; i >= position; --i) {
        hksi_lua_rawgeti(state, 1, i);
        hksi_lua_rawseti(state, 1, i + 1);
    }
    hksi_lua_rawseti(state, 1, position);
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_addchar(luaL_Buffer *apLuaL_Buffer, char acValue) {
    hksi_luaL_addchar(apLuaL_Buffer, acValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int coroutine_running(lua_State *state) {
    if (hksi_lua_pushthread(state)) {
        hksi_lua_settop(state, -2);
        hksi_lua_pushnil(state);
    }
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

int LuaState::Error(const char *format, ...) {
    va_list args;
    lua_State * state = GetCState();
    luaL_where(state, 0);
    va_start(args, format);
    lua_pushvfstring(state, format, args);
    va_end(args);
    hks::S_API_STACK_PUSH(state, hks_obj_newlstringhashed(state, "\n", 1, 0x6b36abba));
    hks_traceback(state, state, 0, 10);
    lua_concat(state, 4);
    return lua_error(state);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int lua_gethookmask(lua_State *apLua_State) {
    return hksi_lua_gethookmask(apLua_State);
}

int hksf_vfprint(HksFile *file, const char *format, char *args) {
    return vfprintf(reinterpret_cast<FILE *>(file->m_file), format, args);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int math_deg(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, x * 57.295779513082320877f);
    return 1;
}

void Preprocessor::Action::initUint(ActionType type, CompilerStateInterface *stateInterface, unsigned int arg) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgUint.arg1 = arg;
}

inline GettableProfiler::NodeB::NodeB() {
    for (int i = 0; i < 14; ++i) {
        m_children[i] = 0;
        m_mtFreq[i] = 0;
    }
}

template <class ALLOCATOR, bool RAISE_ERROR>
void * getMemoryGeneric(lua_State *state, unsigned __int64 size, AllocTypes type) {
    HksGlobal * global = state->m_global;
    if (size == 0)
        return 0;
    global->m_collector.checkStep(state, 1);
    int tries = 3;
    do {
        --tries;
        void * memory = ALLOCATOR::allocate(global->m_memory, size, type);
        if (memory)
            return memory;
        if (tries == 0) {
            if (!RAISE_ERROR)
                return 0;
            OutOfMemoryError(state, size);
            tries = 3;
        }
        state->m_global->m_collector.stepNonIncremental(state, GC_CALL_EMERGENCY);
    } while (tries != 0);
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject::LuaObject(const LuaStackObject &stackObject) : m_state(0), m_next(0) {
    AddToLinkedList(stackObject.GetState());
    hks_obj_getstack(stackObject.GetCState(), stackObject, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int CompilerReader::hasMore() const {
    return m_streamState == STREAM_OK ? 1 : 0;
}

void CodeGenerator::FunctionGenerationState::popConstantsHash() { hksi_lua_pop(m_state, 1); }

void DebugInstance::Tick(lua_State *state) {
    if (m_DebuggerLevel == 0) {
        m_activeState = state;
        m_DebuggerLevel = 1;
        m_owner->OnTick(this);
        --m_DebuggerLevel;
        m_activeState = 0;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_addlstring(luaL_Buffer *buffer, const char *string, unsigned __int64 length) {
    while (length) {
        unsigned __int64 size = bufferSpaceLeft(buffer);
        if (size > length)
            size = length;
        if (size) {
            memcpy(buffer->p, string, size);
            buffer->p += size;
            string += size;
            length -= size;
        } else {
            hksi_bufferToStack(buffer);
        }
    }
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// Runs protected, so that the buffer is freed after an error, too.
static int serialize_persist(lua_State *state) {
    luaL_checkany(state, 2);
    hksi_lua_settop(state, 2);
    int error;
    {
        MemoryBuffer buffer(state);
        hks_pushnamedcclosure(state, persist_wrapper, 0, "persist_wrapper", 0);
        hksi_lua_insert(state, 1);
        hksi_lua_pushlightuserdata(state, &buffer);
        error = lua_pcall(state, 3, 1, 0);
    }
    if (error)
        return lua_error(state);
    return 1;
}

unsigned __int64 StringTable::profileDumpAllocations(lua_State *state) const {
    unsigned __int64 size = getSize() * sizeof(InternString *);
    for (unsigned int i = 0; i < getSize(); ++i) {
        InternString * string = get(i);
        if (string && !string->isStatic())
            size += string->getAllocatedSize();
    }
    return size;
}

}}  // namespace hkbInternal::hks

bool hkbLuaBase::isLuaDebuggerConnected(void *apBuffer) {
    return false;
}

namespace hkbInternal {

int hksf_fclose(HksFile *file, bool closeHandle) {
    int result = 0;
    if (closeHandle)
        result = fclose(reinterpret_cast<FILE *>(file->m_file));
    deleteFile(file);
    return result;
}

int hksi_lua_sethook(lua_State *apLua_State, void (*apValue)(lua_State *, lua_Debug *), int aiValue, int aiValue2) {
    apLua_State->m_debugHook.m_count = aiValue2;
    apLua_State->m_debugHook.m_prevPC = 0;
    if (apValue && aiValue != 0) {
        apLua_State->m_debugHook.m_counter = 0;
        apLua_State->m_debugHook.m_callback = apValue;
        apLua_State->m_debugHook.m_mask = aiValue;
    } else {
        apLua_State->m_debugHook.m_callback = 0;
        apLua_State->m_debugHook.m_mask = 0;
    }
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void callBinaryHandler(lua_State *state, const HksObject *a, const HksObject *b, Metamethod method, const char *name, const hksInstruction *pc) {
    HksObject handler = getBinaryHandler(state, a, method);
    if (RegType(handler) == TNIL)
        handler = getBinaryHandler(state, b, method);
    if (RegType(handler) == TNIL) {
        if (method == M_LEN || method == M_UNM)
            hksi_luaL_error(state, "operator %s is not supported for %s %s", name, name, hksi_lua_typename(state, objectType(a)));
        else
            hksi_luaL_error(state, "operator %s is not supported for %s %s %s", name, hksi_lua_typename(state, objectType(a)), name, hksi_lua_typename(state, objectType(b)));
    }
    S_API_STACK_PUSH(state, handler, *a, *b);
    vm_call(state, 2, 1, pc);
}

char CompilerReader::peekLast() const {
    return m_lastByte;
}

static int math_exp(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, expf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_newstruct(lua_State *apLua_State, const char *apString, int aiValue) {
    hksi_hks_newstruct(apLua_State, apString, aiValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// For the garbage collector: the methods that are not yet reachable from the state.
void CodeGenerator::markMethods(void (*callback)(lua_State *, Method *)) {
    if (m_parseResult) {
        callback(m_state, m_parseResult);
        return;
    }
    for (HksDynamicVector<FunctionGenerationState, 4, 4>::iterator it = m_fungenStack.getStartIterator(); it.getValue(); it.next()) {
        FunctionGenerationState * function = it.getValue();
        if (function->m_method)
            callback(m_state, function->m_method);
        if (!function->m_method || !function->m_method->children.data) {
            for (HksDynamicVector<Method *, 8, 2>::iterator child = function->m_childMethods.getStartIterator(); child.getValue(); child.next())
                callback(m_state, *child.getValue());
        }
    }
}

const char * threadGetStatus(lua_State *state, lua_State *thread) {
    if (state == thread)
        return "running";

    switch (thread->m_status) {
    case lua_State::NEW:
        return hksi_lua_gettop(thread) ? "suspended" : "dead";
    case lua_State::RUNNING:
        return "normal";
    case lua_State::YIELDED:
        return "suspended";
    case lua_State::DEAD_ERROR:
        return "dead";
    }
    return 0;
}

void CallStack::init(lua_State *state, lua_State *thread) {
    ActivationRecord * records = static_cast<ActivationRecord *>(getMemoryNoHeader(state, 8 * sizeof(ActivationRecord), Alloc_State_CallStack));
    m_hook_level = -2;
    m_records = records;
    m_lastrecord = m_records + 8;
    m_current = m_records - 1;
}

void HeapVisualizer::pre(HashTable *table) {
    print_object_start(table, "HashTable");
    if (table->m_meta)
        print_link(table->m_meta, "(metatable)");
    HksObject key;
    HksObject value;
    key.t = TNIL;
    int index = 1;
    unsigned int weakness = getTableWeakness(m_root, table);
    bool weakKeys = (weakness >> 1) & 1;
    bool weakValues = weakness & 1;
    for (;;) {
        value = table->getNext(&key);
        if (objectType(&value) == TNIL)
            break;
        if (heavy(key) || heavy(value)) {
            if (heavy(key))
                print_field_link(index, key.v.ptr, weakKeys);
            if (heavy(value))
                print_field_link(index, value.v.ptr, weakValues);
            ++index;
        }
    }
    write("\t</object>\n");
}

static inline int hks_getIntegerValue(float number, int &integer) {
    integer = static_cast<int>(number);
    return static_cast<float>(integer) == number;
}

void Preprocessor::Action::initString(ActionType type, CompilerStateInterface *stateInterface, InternString *arg) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgString.arg1 = arg;
}

static int get_garbage_collector_weights(lua_State *state) {
    HksGcWeights weights;
    lua_createtable(state, 0, 12);
    weights = hks_getgcweights(state);
    for (int i = 0; i < 12; ++i) {
        hksi_lua_pushstring(state, hksGcWeightNames[i]);
        int HksGcWeights::* const weight = hksGcWeightMembers[i];
        HksObject * top = state->m_apistack.top;
        hks_obj_newnumber(static_cast<float>(weights.*weight), top);
        ++top;
        state->m_apistack.top = top;
        hks_obj_settable(state, top - 3, top - 2, top - 1);
        hksi_lua_pop(state, 2);
    }
    return 1;
}

inline void GettableProfiler::NodeB::destroy(lua_State *state) {
    for (int i = 0; i < 14; ++i) {
        if (m_children[i]) {
            freeMemoryExternal(state, m_children[i], sizeof(NodeC));
            m_children[i] = 0;
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject::LuaObject(const LuaObject &arLuaObject) : m_state(0), m_next(0) {
    LuaState *pState = arLuaObject.m_state;
    m_state = pState;
    if (pState)
        AddToLinkedList(arLuaObject.m_state);
    m_object = arLuaObject.m_object;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void CodeGenerator::onDefstructDefSlot(InternString *name, InternString *typeName) {
    if (!m_settings.isEmitStruct())
        return;
    if (!m_structProto.checkNewSlotName(name))
        signalError("Duplicate slot name.");
    if (!m_structProto.canAddSlot())
        signalError("Too many slots in the structure. Cannot add any more.");
    HksObjectType type = StructUtil::resolveType(typeName);
    if (type != TNONE) {
        if (type == TANY)
            type = TNIL;
        else if (type == TSTRUCT)
            signalError("Cannot use 'struct' as a type name. Must be a structure name.");
        else if (type == TUI64)
            signalError("Unable to store UI64 values in a structure.");
        m_structProto.addSlot(name, type);
    } else {
        const StructProto * proto = StructUtil::findProto(m_state, typeName);
        if (!proto) {
            if (typeName == m_structProto.getName())
                proto = &m_structProto;
            else
                signalError("Undefined structure type '%s' in slot definition.", typeName);
        }
        m_structProto.addSlot(name, proto);
    }
}

void MemoryManager::init(void * (*allocator)(void *, void *, unsigned __int64, unsigned __int64), void *userData) {
    memset(this, 0, sizeof(MemoryManager));
    m_allocator = allocator;
    m_allocatorUd = userData;
    m_used = sizeof(HksGlobal);
    m_highwatermark = sizeof(HksGlobal);
}

static int os_tmpname(lua_State *state) {
    char name[L_tmpnam_s];
    if (tmpnam_s(name, L_tmpnam_s))
        return luaL_error(state, "unable to generate a unique filename");
    hksi_lua_pushstring(state, name);
    return 1;
}

void Serializer::unpersist() {
    hksi_lua_createtable(m_state, 8, 0);
    Header header;
    read(&header, sizeof(header));
    if (header.m_tag[0] != 'K' || header.m_tag[1] != 'O' || header.m_tag[2] != 'R' || header.m_tag[3] != 'E')
        hksi_luaL_error(m_state, "File header is not valid. Tag is %c%c%c%c when it should be \"KORE\"", header.m_tag[0], header.m_tag[1], header.m_tag[2], header.m_tag[3]);
    if (header.m_version != 4)
        hksi_luaL_error(m_state, "File was saved with version %d, but the runtime version is %d", header.m_version, 4);
    unpersistNext();
    hksi_lua_remove(m_state, 2);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

// For the name of a structure or for one of its instances.
int hksi_hks_structid(lua_State *state, int index) {
    int none;
    const HksObject * object = indexToHksObjectSafe(state, index, none);
    if (none)
        return 0;
    int type = objectType(object);
    if (type == TSTRING) {
        const StructProto * proto = StructUtil::findProto(state, object->v.str);
        if (!proto)
            return 0;
        return proto->getIndex();
    }
    if (type == TSTRUCT)
        return object->v.tstruct->getProto()->getIndex();
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int math_floor(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, floorf(x));
    return 1;
}

void StructProto::enableMeta(const StructProto *proto) {
    m_hasMeta = 1;
    m_slots[1].m_type = TSTRUCT;
    m_slots[1].m_protoIndex = proto->m_protoIndex;
}

// The times go out in milliseconds, 30 frames at once.
void DebugInstance::SendRuntimeProfileStats(lua_State *state) {
    if (m_DebuggerLevel != 0)
        return;
    m_activeState = state;
    if (runtimeProfileSendBufferWritePosition == 30) {
        m_DebuggerLevel = 1;
        m_owner->OnRuntimeProfileStats(this, runtimeProfileSendBuffer);
        --m_DebuggerLevel;
        runtimeProfileSendBufferWritePosition = 0;
    }
    const RuntimeProfileData & data = state->m_global->m_runProfilerData;
    double secondsPerTick = 1.0 / hks_calculateFrequency();
    runtimeProfileSendBuffer[runtimeProfileSendBufferWritePosition].hksTime = static_cast<int>(data.frameStats.hksTime * secondsPerTick * 1000.0);
    runtimeProfileSendBuffer[runtimeProfileSendBufferWritePosition].callbackTime = static_cast<int>(data.frameStats.callbackTime * secondsPerTick * 1000.0);
    runtimeProfileSendBuffer[runtimeProfileSendBufferWritePosition].gcTime = static_cast<int>(data.frameStats.gcTime * secondsPerTick * 1000.0);
    runtimeProfileSendBuffer[runtimeProfileSendBufferWritePosition].cFinalizerTime = static_cast<int>(data.frameStats.cFinalizerTime * secondsPerTick * 1000.0);
    runtimeProfileSendBuffer[runtimeProfileSendBufferWritePosition].heapSize = state->m_global->m_memory.getOccupiedMemory();
    runtimeProfileSendBuffer[runtimeProfileSendBufferWritePosition].num_newuserdata = data.frameStats.num_newuserdata;
    runtimeProfileSendBuffer[runtimeProfileSendBufferWritePosition].num_pushstring = data.frameStats.num_pushstring;
    ++runtimeProfileSendBufferWritePosition;
    m_activeState = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

// Numbers come before strings, and these before the other types.
inline bool KeyValue::operator<(const KeyValue &other) const {
    if (key.Type() == other.key.Type())
        return key < other.key;
    if (key.IsNumber())
        return true;
    if (key.IsString()) {
        if (other.key.Type() == TIFUNCTION || other.key.IsNumber())
            return false;
        return true;
    }
    return false;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

static void hksDefaultLogger(lua_State *, const char *, ...) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Debugger::OnLoadNamedString(DebugInstance *apDebugInstance, const char *apString, unsigned __int64 aiValue, const char *apString2,
                                 char *apString3, unsigned __int64 aiValue2) {
    OnLoadNamedStringCallback(apDebugInstance, apString, aiValue, apString2, apString3, aiValue2);
}

void BreakpointList::Remove(Breakpoint *breakpoint) {
    RemoveFromList(breakpoint);
    int index = breakpoint->getLineNumber() % 128;
    Breakpoint * previous = 0;
    for (Breakpoint * current = m_list[index]; current; previous = current, current = current->getNext()) {
        if (current == breakpoint) {
            if (previous)
                previous->setNext(current->getNext());
            if (m_list[index] == current)
                m_list[index] = current->getNext();
            current->Destroy(m_parent);
            return;
        }
    }
}

void Preprocessor::Action::initStringString(ActionType type, CompilerStateInterface *stateInterface, InternString *arg1, InternString *arg2) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgStringString.arg1 = arg1;
    m_args.ArgStringString.arg2 = arg2;
}

void Parser::parseConditional() {
    m_acceptor->onConditionalStart();
    parseExpression();
    m_acceptor->onConditionalEnd();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_remove(const char *fileName) {
    return remove(fileName);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void * MemoryManager::allocate(unsigned __int64 size, AllocTypes type) {
    ChunkHeader * chunk = static_cast<ChunkHeader *>(allocateNoHeader(size, type));
    if (chunk) {
        chunk->setup(m_chunkColor, type, size);
        m_allocationList.addToStart(chunk);
        return chunk;
    }
    return 0;
}

}}  // namespace hkbInternal::hks

int hkbLuaBase::getFileInfoFromFunction(void *luaState, const char *function, LuaFileInfo &info) {
    using namespace hkbInternal;
    lua_State * state = convertToLuaState(luaState);
    lua_Debug record;
    hksi_lua_getfield(state, LUA_GLOBALSINDEX, function);
    const int found = lua_getinfo(state, ">S", &record);
    if (found) {
        info.m_fileName = record.source;
        info.m_lineNumber = record.linedefined;
    }
    return found;
}

namespace hkbInternal { namespace hks {

static int io_write_file(lua_State *state) {
    io_file_handle * handle = static_cast<io_file_handle *>(luaL_checkudata(state, 1, "FILE*"));
    return write_file(state, handle->f, 2, hksi_lua_gettop(state));
}

static int math_fmod(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    float y = luaL_checknumber(state, 2);
    hksi_lua_pushnumber(state, fmodf(x, y));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject::~LuaObject() {
    RemoveFromLinkedList();
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hks_obj_equal(lua_State *state, const HksObject *a, const HksObject *b) {
    if (equalTObject(a, b))
        return 1;
    HksObject handler = getcomphandler(state, a, b, M_EQ);
    if (RegType(handler) == TNIL)
        return 0;
    HksObject result = call_meta_two(state, handler, a, b);
    return hks_obj_toboolean(&result);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void StringTable::init(lua_State *state, unsigned int size) {
    m_count = 0;
    m_mask = size - 1;
    m_data = static_cast<InternString **>(state->m_global->m_memory.allocateNoHeader(size * sizeof(InternString *), Alloc_String_Table));
    memset(m_data, 0, size * sizeof(InternString *));
    m_pinnedStrings = 0;
}

void GettableProfiler::NodeB::inc(lua_State *state, unsigned int keyType, bool hasMetatable, unsigned int valueType) {
    if (!m_children[keyType])
        m_children[keyType] = new (getMemoryExternal(state, sizeof(NodeC))) NodeC();
    if (hasMetatable)
        ++m_mtFreq[keyType];
    ++m_children[keyType]->m_freq[valueType];
}

void StructProto::enableMeta(HksObjectType type) {
    m_hasMeta = 1;
    m_slots[1].m_type = static_cast<unsigned char>(type);
    m_slots[1].m_protoIndex = 0;
}

void CallStack::grow(lua_State *state) {
    const int used = getLevel() + 1;
    const unsigned __int64 oldBytes = getAllocatedSize();
    const int newSize = used * 2;
    m_lastrecord = m_records;
    ActivationRecord * records = static_cast<ActivationRecord *>(getMemoryNoHeader(state, newSize * sizeof(ActivationRecord), Alloc_State_CallStack));
    ActivationRecord * oldRecords = m_records;
    memcpy(records, oldRecords, used * sizeof(ActivationRecord));
    m_records = records;
    m_lastrecord = records + newSize;
    m_current = records + (used - 1);
    freeMemoryNoHeader(state, oldRecords, oldBytes, Alloc_State_CallStack);
}

static int unpersist_wrapper(lua_State *state) {
    StringReader * reader = static_cast<StringReader *>(hksi_lua_touserdata(state, 2));
    hksi_lua_pop(state, 1);
    hksL_checktable(state, 1);
    hks_unpersist(state, StringReader::Read, reader);
    return 1;
}

void Debugger::OnFileLoad(DebugInstance *apDebugInstance, const char *apString) {
    OnFileLoadCallback(apDebugInstance, apString);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject &LuaObject::operator=(const LuaObject &arLuaObject) {
    RemoveFromLinkedList();
    m_state = arLuaObject.m_state;
    m_object = arLuaObject.m_object;
    if (m_state)
        AddToLinkedList(m_state);
    return *this;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int io_write(lua_State *state) {
    HksFile * file = getDefaultFile(state, 2);
    return write_file(state, file, 1, hksi_lua_gettop(state) - 1);
}

static int table_create(lua_State *state) {
    int numArray = luaL_checkinteger(state, 1);
    int numHash = luaL_checkinteger(state, 2);
    lua_createtable(state, numArray, numHash);
    return 1;
}

void Parser::parseBlock() {
    m_acceptor->onEnterBlock(0);
    parseChunk();
    m_acceptor->onLeaveBlock();
}

static int base_getfenv(lua_State *state) {
    lua_Debug debug;
    if (hksi_lua_gettop(state) > 0) {
        if (hksi_lua_isnumber(state, 1)) {
            int level = hksi_lua_tointeger(state, 1);
            hksi_lua_settop(state, 0);
            if (level == 0) {
                hksi_lua_pushthread(state);
            } else {
                luaL_argcheck(state, level >= 0, 1, "level must be non-negative");
                if (!lua_getstack(state, level, &debug))
                    return luaL_error(state, "invalid level %d", level);
                lua_getinfo(state, "f", &debug);
                if (hksi_lua_isnil(state, -1))
                    return luaL_error(state, "no function environment for tail call at level %d", level);
            }
        } else if (!hksi_lua_isifunction(state, 1)) {
            hksi_lua_settop(state, 0);
            hksi_lua_pushthread(state);
        }
    } else {
        if (!lua_getstack(state, 1, &debug))
            return luaL_error(state, "Invalid level");
        lua_getinfo(state, "f", &debug);
    }
    hksi_lua_getfenv(state, 1);
    return 1;
}

void Preprocessor::Action::initUint64Tid(ActionType type, CompilerStateInterface *stateInterface, unsigned __int64 arg1, int arg2) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgUint64Tid.arg1 = arg1;
    m_args.ArgUint64Tid.arg2 = arg2;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_rename(const char *from, const char *to) {
    return rename(from, to);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int math_frexp(lua_State *state) {
    int exponent;
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, static_cast<float>(frexp(x, &exponent)));
    hksi_lua_pushinteger(state, exponent);
    return 2;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int vm_intern_inext(lua_State *state) {
    int index = luaL_checkinteger(state, 2) + 1;
    hksi_lua_rawgeti(state, 1, index);
    if (hksi_lua_isnil(state, -1))
        return 1;
    hksi_lua_pushinteger(state, index);
    hksi_lua_replace(state, -3);
    return 2;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

HksObject getrelhandler(lua_State *state, const HksObject *a, const HksObject *b, Metamethod method, const char *name) {
    HksObject handler = getcomphandler(state, a, b, method);
    if (RegType(handler) == TNIL)
        hksi_luaL_error(state, "operator %s is not supported for %s %s %s", name, hksi_lua_typename(state, objectType(a)), name, hksi_lua_typename(state, objectType(b)));
    return handler;
}

void Visitor::visit_children(UserData *userData) {
    visit_item(userData->m_env);
    visit_item(userData->m_meta);
    visit_item(static_cast<UserData *>(userData->getNext()));
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_addlstring(luaL_Buffer *apLuaL_Buffer, const char *apString, unsigned __int64 aiValue) {
    hksi_luaL_addlstring(apLuaL_Buffer, apString, aiValue);
}

int lua_sethook(lua_State *apLua_State, void (*apValue)(lua_State *, lua_Debug *), int aiValue, int aiValue2) {
    return hksi_lua_sethook(apLua_State, apValue, aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int io_flush_file(lua_State *state) {
    hksf_fflush(static_cast<io_file_handle *>(luaL_checkudata(state, 1, "FILE*"))->f);
    return 0;
}

// A set of characters is a bitmap of 256 bits.
static int bitmap_clear(unsigned int *bitmap) {
    memset(bitmap, 0, 8 * sizeof(unsigned int));
    return 0;
}

void BytecodeReader::Reader::getMore() {
    unsigned __int64 uiValue;
    const char *pValue = m_reader(m_state, m_readerData, &uiValue);
    if (pValue && uiValue != 0) {
        m_bytesRemaining = uiValue;
        m_bufferPos = pValue;
    } else {
        m_streamState = STREAM_END;
    }
}

void StructProto::addSlot(InternString *apInternString) {
    addSlotImpl(apInternString, TNIL, 0xFFFF);
}

int Debugger::OnPrint(DebugInstance *apDebugInstance, int aiValue) {
    return OnPrintCallBack(apDebugInstance, aiValue);
}

static int table_getn(lua_State *state) {
    hksL_checktable(state, 1);
    hksi_lua_pushinteger(state, static_cast<int>(hksi_lua_objlen(state, 1)));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

static void WriteKey(LuaStateOutFile &file, LuaObject &key) {
    if (key.IsNumber()) {
        file.Print("[%.16g]", key.GetNumber());
    } else if (key.IsString()) {
        const char * name = key.GetString();
        bool isIdentifier = true;
        if (isdigit(*name))
            isIdentifier = false;
        while (*name) {
            if (!isalnum(*name) && *name != '_') {
                isIdentifier = false;
                break;
            }
            ++name;
        }
        if (isIdentifier) {
            file.Print("%s", key.GetString());
        } else {
            file.Print("[");
            unsigned __int64 length = key.StrLen();
            luaI_addquotedbinary(file, key.GetString(), length);
            file.Print("]");
        }
    }
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Parser::parseIfTestThen() {
    m_acceptor->onIfBranch();
    m_lexer->readToken();
    parseConditional();
    checkExpectedToken(0x400012);
    m_acceptor->onIfThenStart();
    parseBlock();
    m_acceptor->onIfThenEnd();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaopen_hks(lua_State *state) {
static const luaL_Reg havokscriptFunctions[] = {
    {"compilerSettings", compiler_settings},
    {"setgcweights", set_garbage_collector_weights},
    {"getgcweights", get_garbage_collector_weights},
    {0, 0},
};
    hksL_register(state, "havokscript", havokscriptFunctions, 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

lua_State * MemoryManager::allocateMainState() {
    lua_State * state = static_cast<lua_State *>(externalAllocate(0, 0, sizeof(lua_State)));
    if (state) {
        m_used += sizeof(lua_State);
        m_highwatermark += sizeof(lua_State);
        m_state = state;
        state->setup(m_chunkColor, Alloc_State, sizeof(lua_State));
        m_allocationList.addToStart(state);
        return state;
    }
    return 0;
}

static int serialize_unpersist(lua_State *state) {
    hksi_lua_settop(state, 2);
    int error;
    {
        StringReader reader(state);
        hksi_lua_pop(state, 1);
        hks_pushnamedcclosure(state, unpersist_wrapper, 0, "unpersist_wrapper", 0);
        hksi_lua_insert(state, 1);
        hksi_lua_pushlightuserdata(state, &reader);
        error = lua_pcall(state, 2, 1, 0);
    }
    if (error)
        return lua_error(state);
    return 1;
}

HksClosure * createHksClosure(lua_State *state, Method *method, HashTable *environment) {
    const unsigned int numUpvalues = method->num_upvals;
    HksClosure * closure = static_cast<HksClosure *>(getMemory(state, sizeof(HksClosure) - sizeof(UpValue *) + numUpvalues * sizeof(UpValue *), Alloc_Closure));
    closure->m_method = method;
    closure->m_mayHaveUpvalues = 0;
    closure->m_env = environment;
    closure->m_cache.m_numRegisters = method->m_numRegisters;
    closure->m_cache.m_flags = method->m_flags;
    closure->m_cache.num_params = method->num_params;
    closure->m_cache.consts = method->constants.data;
    closure->m_cache.inst = method->instructions.data;
    for (unsigned int i = 0; i < numUpvalues; ++i)
        closure->m_upvalues[i] = 0;
    return closure;
}

inline unsigned __int64 GettableProfiler::NodeB::count() const {
    unsigned __int64 total = 0;
    for (int i = 0; i < 14; ++i) {
        if (m_children[i])
            total += m_children[i]->count();
    }
    return total;
}

static int coroutine_status(lua_State *state) {
    luaL_checktype(state, 1, LUA_TTHREAD);
    lua_State * coroutine = hksi_lua_tothread(state, 1);
    hksi_lua_pushstring(state, threadGetStatus(state, coroutine));
    return 1;
}

void Preprocessor::Action::initBoolUint(ActionType type, CompilerStateInterface *stateInterface, int arg1, unsigned int arg2) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgBoolUint.arg1 = arg1;
    m_args.ArgBoolUint.arg2 = arg2;
}

void Visitor::visit_children(cclosure *closure) {
    visit_item(closure->m_env);
    HksObject * upvalues = closure->m_upvalues;
    for (int i = 0; i < closure->m_numUpvalues; ++i)
        visit_item(upvalues[i]);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void replace_with_slash(char *string, char from, char to) {
    for (; *string; ++string) {
        if (*string == from)
            *string = to;
    }
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

BytecodeWriter::BytecodeWriter(lua_State *apLua_State, int (*apValue)(lua_State *, const void *, unsigned __int64, void *), void *apBuffer,
                               HksBytecodeStrippingLevel aeHksBytecodeStrippingLevel, BytecodeWriter *apBytecodeWriter) :
                               m_state(apLua_State), m_writer(apValue), m_writerData(apBuffer), m_stripLevel(aeHksBytecodeStrippingLevel),
                               m_swapEndian(0), m_status(0), m_seenPrototypes(0), m_gcPrev(apBytecodeWriter), m_offset(0) {
    m_prototypesTable = HashTable::Create(apLua_State, 0, 0);
    if (m_state->m_global->m_bytecodeDumpEndianness == HKS_BYTECODE_BIG_ENDIAN)
        m_swapEndian = 1;
}

int math_ldexp(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    int exponent = luaL_checkinteger(state, 2);
    hksi_lua_pushnumber(state, static_cast<float>(ldexp(x, exponent)));
    return 1;
}

static int io_flush(lua_State *state) {
    hksf_fflush(getDefaultFile(state, 2));
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_addsize(luaL_Buffer *apLuaL_Buffer, unsigned __int64 aiValue) {
    apLuaL_Buffer->p += aiValue;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline int StringTable::isEmptySlot(unsigned int hash) const { return !m_data[hash & m_mask]; }

void StructProto::addSlot(InternString *apInternString, HksObjectType aeHksObjectType) {
    addSlotImpl(apInternString, aeHksObjectType, 0xFFFF);
}

static int table_remove(lua_State *state) {
    hksL_checktable(state, 1);
    int size = static_cast<int>(hksi_lua_objlen(state, 1));
    int position = luaL_optinteger(state, 2, size);
    if (position < 1 || position > size)
        return 0;

    hksi_lua_rawgeti(state, 1, position);
    for (; position < size; ++position) {
        hksi_lua_rawgeti(state, 1, position + 1);
        hksi_lua_rawseti(state, 1, position);
    }
    hksi_lua_pushnil(state);
    hksi_lua_rawseti(state, 1, size);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::Reset() {
    RemoveFromLinkedList();
    m_object.t = 0;
    m_object.v.native = 0;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hks_obj_rawequal(lua_State *, const HksObject *a, const HksObject *b) { return equalTObject(a, b); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Serializer::unpersistNil() {
    lua_State *pState = m_state;
    HksObject *pTop = pState->m_apistack.top;
    pTop->t = 0;
    pState->m_apistack.top = &pTop[1];
}

}}  // namespace hkbInternal::hks

hkbInternal::lua_State *hkbLuaBase::convertToLuaState(void *apBuffer) {
    return static_cast<hkbInternal::lua_State *>(apBuffer);
}

namespace hkbInternal { namespace hks {

void BreakpointList::DeleteAll() {
    for (int i = 0; i < 128; ++i) {
        Breakpoint * breakpoint = m_list[i];
        while (breakpoint) {
            Breakpoint * next = breakpoint->getNext();
            breakpoint->Destroy(m_parent);
            breakpoint = next;
        }
        m_list[i] = 0;
    }
    m_first = 0;
}

int Debugger::OnCFunctionCall(DebugInstance *instance, const cclosure *function) {
    if (m_runMode != RUN_CONTINUE) {
        Debugger_manageEntryPC entryPC(this, instance->State());
        return OnCFunctionCallBack(instance, function);
    }
    return 0;
}

static int io_close_file(lua_State *state) {
    io_file_handle * handle = static_cast<io_file_handle *>(luaL_checkudata(state, 1, "FILE*"));
    int result = 0;
    if (!handle->f)
        return luaL_error(state, "try to close a closed file");

    switch (handle->type) {
    case REGULAR:
        result = hksf_fclose(handle->f, true);
        break;
    case POPEN:
        result = hksf_pclose(handle->f);
        break;
    case NOCLOSE:
        hksi_lua_pushnil(state);
        hksi_lua_pushlstring(state, "Cannot close std file.", 22);
        return 2;
    case TMPFILE:
        result = hksf_fclose(handle->f, true);
        break;
    }
    handle->f = 0;

    if (result == -1) {
        hksi_lua_pushnil(state);
        pushstrerror(state, 0);
        return 3;
    }
    hksi_lua_pushboolean(state, 1);
    return 1;
}

void CallStack::recoverFromError(lua_State *apLua_State, int aiValue, HksObject *apHksObject) {
    closePendingUpvalues(apLua_State, apHksObject);
    m_current = &m_records[aiValue];
}

void CodeGenerator::onParseStart() {
    InternString * name = m_state->m_global->m_stringTable.internPinned(m_state, "(main chunk)", 12);
    new (&m_fungenStack.increment()) FunctionGenerationState(m_state, this, name);
    getTopFun().m_flags = VARARG_ISVARARG;
    getTopFun().pushConstantsHash();
    if (m_settings._isHksGlobalMemoTestingMode())
        appendCodeABC(HKS_OPCODE_RETURN, 0, 1, 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_structid(lua_State *apLua_State, int aiValue) {
    return hksi_hks_structid(apLua_State, aiValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int math_log(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, logf(x));
    return 1;
}

static void bitmap_union(unsigned int *bitmap, const unsigned int *other) {
    for (int i = 0; i < 8; ++i)
        bitmap[i] |= other[i];
}

void Preprocessor::Action::initNumber(ActionType type, CompilerStateInterface *stateInterface, float arg) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgNumber.arg1 = arg;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_addstring(luaL_Buffer *buffer, const char *string) { hksi_luaL_addlstring(buffer, string, strlen(string)); }

static const hksInstruction * getPC(lua_State *state, lua_Debug *record) {
    if (record->is_tail_call)
        return 0;
    return state->m_callStack.getPC(state, record->callstack_level);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignBoolean(LuaState *state, const bool value) {
    ChangeState(state);
    hks_obj_newboolean(value, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Parser::parseIf(unsigned int auiValue) {
    m_acceptor->onIfStart();
    parseIfTestThen();
    while (m_lexer->getCurrentToken().getId() == 0x400005) {
        m_acceptor->onElseifStart();
        parseIfTestThen();
    }
    if (m_lexer->getCurrentToken().getId() == 0x400004) {
        m_acceptor->onElseStart();
        m_lexer->readToken();
        parseBlock();
        m_acceptor->onElseEnd();
    } else {
        m_acceptor->onIfEnd();
    }
    checkExectedClosing(0x40000A, 0x400006, auiValue);
}

inline void GarbageCollector::checkIncrement(VisitData_Header *visitData) {
    if (m_stepsLeft < m_target)
        yield(visitData);
}

inline void StringTable::insert(InternString *string, const unsigned int hash) {
    unsigned int index = hash;
    while (!isEmptySlot(index))
        ++index;
    m_data[index & m_mask] = string;
}

void Serializer::unpersistBoolean() {
    int value = readInt();
    hksi_lua_pushboolean(m_state, value);
}

void Visitor::visit_children(HksClosure *closure) {
    visit_item(closure->m_method);
    visit_item(closure->m_env);
    visit_item(closure->m_cache);
    UpValue ** upvalue = closure->m_upvalues;
    for (int i = 0; i < closure->m_method->num_upvals; ++i, ++upvalue)
        visit_item(*upvalue);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_mkdir(const char *name) {
    return _mkdir(name);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void DebugInstance::Exception(lua_State *state, const int error, const char *message) {
    if (m_DebuggerLevel == 0) {
        if (state->m_callStack.containsAnyLua(state)) {
            m_DebuggerLevel = 1;
            m_activeState = state;
            SaveStateForDebugging(state, 0);
            m_owner->OnLuaException(this, error, message);
            RestoreStateAfterDebugging(state);
            --m_DebuggerLevel;
            m_activeState = 0;
        }
    }
}

void HeapVisualizer::pre(UserData *userData) {
    print_object_start(userData, "UserData");
    write("\t\t<size>%lld</size>\n", userData->getPayloadSize());
    HashTable * environment = userData->m_env;
    if (environment != m_root->globals.v.table)
        print_link(environment, "environment");
    write("\t</object>\n");
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int vm_intern_next(lua_State *state) {
    hksL_checktable(state, 1);
    hksi_lua_settop(state, 2);
    if (!hksi_lua_next(state, 1)) {
        hksi_lua_pushnil(state);
        hksi_lua_pushnil(state);
    }
    return 2;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int wrap_resume(lua_State *state) {
    lua_State * coroutine = hksi_lua_tothread(state, lua_upvalueindex(1));
    int numResults = coroutine_resume_helper(state, coroutine, hksi_lua_gettop(state));
    if (numResults < 0)
        lua_error(state);
    return numResults;
}

void StructProto::addSlot(InternString *apInternString, const StructProto *apStructProto) {
    addSlotImpl(apInternString, TSTRUCT, apStructProto->m_protoIndex);
}

inline void * getMemoryNoSweepAllocator::allocate(MemoryManager &memory, unsigned __int64 size, AllocTypes type) { return memory.allocateNonSweptMemory(size, type); }

void BytecodeReader::Reader::signalError(const char *apString) {
    m_owner->signalError(apString);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_addstring(luaL_Buffer *apLuaL_Buffer, const char *apString) {
    hksi_luaL_addstring(apLuaL_Buffer, apString);
}

void hks_obj_getfenv(lua_State *, const HksObject *object, HksObject *environment) {
    HashTable * table = 0;
    switch (objectType(object)) {
    case TIFUNCTION:
        table = object->v.closure->m_env;
        break;
    case TCFUNCTION:
        table = object->v.cClosure->m_env;
        break;
    case TTHREAD:
        table = object->v.thread->globals.v.table;
        break;
    case TUSERDATA:
        table = object->v.userData->m_env;
        break;
    }
    if (table) {
        environment->v.table = table;
        environment->t = TTABLE;
    } else {
        environment->t = TNIL;
    }
}

int luaopen_struct(lua_State *state) {
static const luaL_Reg structlib[] = {
    {"totable", struct_totable},
    {"isdefined", struct_isdefined},
    {"describe", struct_describe},
    {"name", struct_name},
    {"create", struct_create},
    {0, 0},
};
    hksL_register(state, "struct", structlib, 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static inline int Equal(const HksObject &a, const HksObject &b) {
    switch (RegType(a)) {
    case TNIL:
        return 1;
    case TBOOLEAN:
        return RegBoolean(a) == RegBoolean(b);
    case TNUMBER:
        return RegNumber(a) == RegNumber(b);
    default:
        return RegPointer(a) == RegPointer(b);
    }
}

static int math_log10(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, log10f(x));
    return 1;
}

inline GettableProfiler::GettableProfiler(const char *name) : IProfiler(name) {}

void * getMemoryNoSweep(lua_State *state, unsigned __int64 size, AllocTypes type) { return getMemoryGeneric<getMemoryNoSweepAllocator, true>(state, size, type); }

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignInteger(LuaState *state, const int value) {
    ChangeState(state);
    hks_obj_newinteger(value, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Serializer::unpersistLightUserData() {
    void * value;
    read(&value, sizeof(value));
    hksi_lua_pushlightuserdata(m_state, value);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_hks_createstruct(lua_State *apLua_State, const hks::StructProto *apStructProto) {
    hks::StructInst *pNewInstance = hks::StructUtil::newInstance(apLua_State, apStructProto);
    HksObject *pTop = apLua_State->m_apistack.top;
    pTop->v.cClosure = reinterpret_cast<hks::cclosure *>(pNewInstance);
    pTop->t = 12;
    apLua_State->m_apistack.top = &pTop[1];
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Preprocessor::Action::initUnOpr(ActionType type, CompilerStateInterface *stateInterface, unsigned int arg) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgUnOpr.arg1 = arg;
}

inline void GarbageCollector::checkLocalIncrement(const int stepsLeft) {
    if (stepsLeft < m_target)
        yield(0);
}

void BytecodeReader::Reader::readAlignmentBytes() {
    char bytes[4];
    readBytes<1>(bytes, ((m_offset + 3) & ~3ull) - m_offset);
}

// Counts the types of the table and of the key; the lowest number is for no value.
void GettableProfiler::profile(lua_State *state, const HksObject *constants, HksObject *base, unsigned int insn) {
    bool hasMetatable = false;
    const HksObject & table = base[GET_OPERAND_B(insn)];
    unsigned int tableType = objectType(&table) + 1;
    S_API_STACK_PUSH(state, table);
    if (hksi_lua_getmetatable(state, -1)) {
        hasMetatable = true;
        hksi_lua_pop(state, 1);
    }
    int operand = GET_OPERAND_CK(insn);
    const HksObject * key = operand >= 0x100 ? &constants[operand & 0xff] : &base[operand];
    m_operandTypeFreq.inc(state, tableType, hasMetatable, objectType(key) + 1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_rmdir(const char *name) {
    return _rmdir(name);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int os_clock(lua_State *state) {
    int seconds = clock() / CLOCKS_PER_SEC;
    hksi_lua_pushnumber(state, static_cast<float>(seconds));
    return 1;
}

unsigned char StructProto::addSlotImpl(InternString *name, HksObjectType type, unsigned short protoIndex) {
    new (&m_slots[m_slotsSize]) StructSlot(name, protoIndex, type, static_cast<unsigned char>(m_slotsSize));
    unsigned char index = static_cast<unsigned char>(m_slotsSize);
    ++m_slotsSize;
    return index;
}

void BytecodeWriter::dumpChar(char value) { dumpBlock(&value, sizeof(value)); }

inline void * getMemoryNoHeaderAllocator::allocate(MemoryManager &memory, unsigned __int64 size, AllocTypes type) { return memory.allocateNoHeader(size, type); }

int Breakpoint::containedInMethod(Method *method) {
    const Method::DebugInfo * debug = method->m_debug;
    const int line = m_line;
    if (debug) {
        if (SameFileAs(debug->source->getData())) {
            for (unsigned int i = 0; i < debug->lineInfo.size; ++i) {
                if (static_cast<int>(debug->lineInfo.data[i]) == line)
                    return 1;
            }
        }
    }
    return 0;
}

int math_max(lua_State *state) {
    int count = hksi_lua_gettop(state);
    float result = luaL_checknumber(state, 1);

    for (int i = 2; i <= count; ++i) {
        float x = luaL_checknumber(state, i);
        if (x > result)
            result = x;
    }

    hksi_lua_pushnumber(state, result);
    return 1;
}

static void bitmap_set(unsigned int *bitmap, int character) { bitmap[static_cast<int>(static_cast<unsigned __int64>(character) >> 5)] |= 1 << (character & 31); }

void * MemoryManager::allocateNonSweptMemory(unsigned __int64 size, AllocTypes type) {
    GenericChunkHeader * chunk = static_cast<GenericChunkHeader *>(allocateNoHeader(size, type));
    if (chunk)
        chunk->setup(m_chunkColor, type, size);
    return chunk;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignLightUserData(LuaState *apLuaState, void *apBuffer) {
    ChangeState(apLuaState);
    m_object.v.cClosure = static_cast<hks::cclosure *>(apBuffer);
    m_object.t = 2;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Serializer::unpersistNumber() {
    float value;
    read(&value, sizeof(value));
    hksi_lua_pushnumber(m_state, value);
}

// A record has the base of its caller.
HksObject * CallStack::getBase(lua_State *state, int level) const {
    if (level == state->m_callStack.getLevel())
        return state->m_apistack.base;
    return m_records[level + 1].m_base;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_next_placeholder(lua_State *apLua_State) {
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void * getMemoryNoHeader(lua_State *state, unsigned __int64 size, AllocTypes type) { return getMemoryGeneric<getMemoryNoHeaderAllocator, true>(state, size, type); }

void BytecodeWriter::dumpInt(int value) {
    int written = m_swapEndian ? endianSwap(value) : value;
    dumpBlock(&written, sizeof(written));
}

void HeapVisualizer::pre(cclosure *closure) {
    print_object_start(closure, "c_function");
    write("\t\t<upvalues>%d</upvalues>\n", closure->m_numUpvalues);
    for (int i = 0; i < closure->m_numUpvalues; ++i) {
        HksObject * upvalue = closureGetUpValue(closure, i + 1);
        if (upvalue && heavy(*upvalue))
            print_field_link(i + 1, upvalue->v.ptr, false);
    }
    HashTable * environment = closure->m_env;
    if (environment != m_root->globals.v.table)
        print_link(environment, "environment");
    write("\t</object>\n");
}

void Visitor::visit_children(Method *method) {
    visit_item(method->instructions);
    visit_item(method->constants);
    visit_item(method->children);
    if (method->m_debug)
        visit_item(method->m_debug);
}

static int coroutine_wrap(lua_State *state) {
    coroutine_create(state);
    hks_pushcclosure(state, wrap_resume, 1, "wrap_resume", 1, 0);
    return 1;
}

InternString *StringTable::internHashed(lua_State *apLua_State, const char *apString, unsigned __int64 aiValue, unsigned int auiValue) {
    return real_intern_inplace(apLua_State, 0, apString, aiValue, auiValue);
}

void Debugger::HandleCallBackAction(DebugInstance *instance, const CallBackActions action) {
    lua_State * state = instance->State();
    switch (action) {
    case ACTION_CONTINUE:
        m_runMode = RUN_CONTINUE;
        break;
    case ACTION_STEP_IN:
        m_targetState = 0;
        m_targetCallstackLevel = -1;
        m_runMode = RUN_STEP_IN;
        break;
    case ACTION_STEP_OUT:
        m_targetState = state;
        m_targetCallstackLevel = 1;
        m_runMode = RUN_STEP_OUT;
        break;
    case ACTION_STEP_OVER: {
        lua_Debug record;
        if (hksi_lua_getstack(state, 0, &record))
            hksi_lua_getinfo(state, "l", &record);
        m_targetState = state;
        m_runMode = RUN_STEP_OVER;
        m_targetCallstackLevel = 0;
        instance->m_debugStepLastLine = record.currentline;
        break;
    }
    }
}

void Preprocessor::Action::initBinOpr(ActionType type, CompilerStateInterface *stateInterface, unsigned int arg) {
    m_type = type;
    m_currentLine = stateInterface->getCurrentLine();
    m_lastLine = stateInterface->getLastLine();
    m_token = stateInterface->getCurrentToken();
    m_args.ArgBinOpr.arg1 = arg;
}

int GarbageCollector::decrementNeedJump(int aiValue) {
    if (m_stepsLeft - aiValue < m_target)
        return 1;
    m_stepsLeft -= aiValue;
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaopen_serialize(lua_State *state) {
static const luaL_Reg serializeFunctions[] = {
    {"persist", serialize_persist},
    {"unpersist", serialize_unpersist},
    {0, 0},
};
    hksL_register(state, "serialize", serializeFunctions, 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onDefstructEnd() {
    if (m_settings.isEmitStruct() != 0) {
        if (m_structProto.getSlotsSize() == 3 && m_structProto.hasMeta() == 0 && m_structProto.hasBacking() == 0)
            signalError("Empty structure definitions are not allowed.");
        const StructProto *pFindProto = StructUtil::findProto(m_state, m_structProto.getName());
        if (pFindProto) {
            if (pFindProto->isEqual(&m_structProto) == 0) {
                signalError("Structure '%s' already has a different definition.", m_structProto.getName());
                if (StructUtil::canAddAnotherProto(m_state) == 0)
                    signalError("Cannot define another structure in this VM: too many structure prototypes.");
                StructUtil::newStructProto(m_state, &m_structProto);
            }
        } else {
            if (StructUtil::canAddAnotherProto(m_state) == 0)
                signalError("Cannot define another structure in this VM: too many structure prototypes.");
            StructUtil::newStructProto(m_state, &m_structProto);
        }
    }
}

inline void * getMemoryAllocator::allocate(MemoryManager &memory, unsigned __int64 size, AllocTypes type) { return memory.allocate(size, type); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

unsigned __int64 hksf_fileLength(HksFile *file) {
    unsigned __int64 position = ftell(reinterpret_cast<FILE *>(file->m_file));
    fseek(reinterpret_cast<FILE *>(file->m_file), 0, SEEK_END);
    unsigned __int64 length = ftell(reinterpret_cast<FILE *>(file->m_file));
    fseek(reinterpret_cast<FILE *>(file->m_file), static_cast<long>(position), SEEK_SET);
    return length;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void BytecodeWriter::dumpUint64(unsigned __int64 value) {
    unsigned __int64 written = m_swapEndian ? endianSwap(value) : value;
    dumpBlock(&written, sizeof(written));
}

void StructProto::addBacking(lua_State *state) {
    unsigned char index = addSlotImpl(const_cast<InternString *>(&StaticStringCache::s_strings[STATIC_STRING_STRUCT_BACK_NAME]), TTABLE, 0xffff);
    m_slots[index].m_specialSlot = HKS_SLOT_BACKING;
    m_hasBacking = 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignNewTable(LuaState *state, const int numArray, const int numHash) {
    ChangeState(state);
    lua_State * cstate = GetCState();
    lua_createtable(cstate, numArray, numHash);
    hks_obj_pop(cstate, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Serializer::unpersistString() {
    luaL_Buffer buffer;
    unsigned __int64 length = readKsSize();
    hksi_luaL_buffinit(m_state, &buffer);
    for (unsigned __int64 i = 0; i < length; i += 512) {
        char * destination = hksi_luaL_prepbuffer(&buffer);
        unsigned __int64 count = length - i;
        if (count > 512)
            count = 512;
        read(destination, count);
        luaL_addsize(&buffer, count);
    }
    hksi_luaL_pushresult(&buffer);
    createUnpersistReference();
}

void netTransportTCPIP::resetSocket() {
    if (!isInvalidSocket(m_sock)) {
        shutdown(m_sock, SD_BOTH);
        closesocket(m_sock);
        m_sock = INVALID_SOCKET;
    }
}

void setMetaTable(lua_State *state, const HksObject *object, const HksObject *metatable) {
    int type = objectType(object);
    switch (type) {
    case TTABLE:
        object->v.table->m_meta = Metatable::make(metatable);
        GC_WRITE_BARRIER(state->m_global->m_collector, object->v.table, metatable);
        break;
    case TUSERDATA:
        object->v.userData->m_meta = Metatable::make(metatable);
        GC_WRITE_BARRIER(state->m_global->m_collector, object->v.userData, metatable);
        break;
    case TSTRUCT:
        object->v.tstruct->setMetaSlot(state, metatable);
        GC_WRITE_BARRIER(state->m_global->m_collector, object->v.tstruct, metatable);
        break;
    default:
        state->m_global->m_registry.v.table->tableInsert(state, &state->m_global->m_staticStringCache.getStringObject(STATIC_STRING_START_TYPE + type), metatable);
        break;
    }
}

// Returns whether the assertion still has to be handled.
bool DebugInstance::Assertion(lua_State *state, const char *message) {
    if (m_DebuggerLevel == 0) {
        if (state->m_callStack.containsAnyLua(state)) {
            m_DebuggerLevel = 1;
            m_activeState = state;
            SaveStateForDebugging(state, 0);
            m_owner->OnLuaAssertion(this, message);
            RestoreStateAfterDebugging(state);
            if (m_owner->m_runMode == Debugger::RUN_STEP_IN) {
                m_activeState = 0;
                --m_DebuggerLevel;
                return false;
            }
            m_activeState = 0;
            --m_DebuggerLevel;
        }
        return true;
    }
    return false;
}

InternString * StringTable::const_intern_inplace(lua_State *state, InternString *string, unsigned __int64 length) {
    return real_intern_inplace(state, string, string->getData(), length, string->getHash());
}

static int coroutine_yield(lua_State *state) {
    return lua_yield(state, hksi_lua_gettop(state));
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static void init_state_common(lua_State *state, lua_State *newState) {
    newState->m_callStack.initApiStack(state, newState);
    newState->m_callStack.init(state, newState);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void * getMemory(lua_State *state, unsigned __int64 size, AllocTypes type) { return getMemoryGeneric<getMemoryAllocator, true>(state, size, type); }

void BytecodeWriter::dumpNumber(float value) {
    float written = m_swapEndian ? endianSwap(value) : value;
    dumpBlock(&written, sizeof(written));
}

static void bitmap_set_range(unsigned int *bitmap, int first, int last) {
    for (int i = first; i <= last; ++i)
        bitmap_set(bitmap, i);
}

void Parser::parseWhile(unsigned int auiValue) {
    m_acceptor->onWhileStart();
    m_lexer->readToken();
    m_acceptor->onWhileConditionStart();
    parseConditional();
    m_acceptor->onWhileConditionEnd();
    m_acceptor->onWhileBodyStart();
    checkExpectedToken(0x400003);
    parseBlock();
    m_acceptor->onWhileBodyEnd();
    checkExectedClosing(0x400015, 0x400006, auiValue);
    m_acceptor->onWhileEnd();
}

void Preprocessor::Action::dispatchAction(CompilerParseAcceptor *acceptor) {
#define DISPATCH(method, arguments) case E_##method: acceptor->method arguments; break;
#define DISPATCH_VOID(method) DISPATCH(method, ())
#define DISPATCH_BOOL(method) DISPATCH(method, (m_args.ArgBool.arg1))
#define DISPATCH_UINT(method) DISPATCH(method, (m_args.ArgUint.arg1))
#define DISPATCH_NUMBER(method) DISPATCH(method, (m_args.ArgNumber.arg1))
#define DISPATCH_STRING(method) DISPATCH(method, (m_args.ArgString.arg1))
#define DISPATCH_STRING_STRING(method) DISPATCH(method, (m_args.ArgStringString.arg1, m_args.ArgStringString.arg2))
#define DISPATCH_BOOL_UINT(method) DISPATCH(method, (m_args.ArgBoolUint.arg1, m_args.ArgBoolUint.arg2))
#define DISPATCH_UINT64_TID(method) DISPATCH(method, (m_args.ArgUint64Tid.arg1, m_args.ArgUint64Tid.arg2))
#define DISPATCH_UNARY(method) DISPATCH(method, (m_args.ArgUnOpr.arg1))
#define DISPATCH_BINARY(method) DISPATCH(method, (m_args.ArgBinOpr.arg1))
    switch (m_type) {
        HKS_PARSE_ACTIONS(DISPATCH_VOID, DISPATCH_BOOL, DISPATCH_UINT, DISPATCH_NUMBER, DISPATCH_STRING, DISPATCH_BOOL_UINT, DISPATCH_UINT64_TID, DISPATCH_UNARY, DISPATCH_BINARY)
        HKS_PARSE_STRUCT_ACTIONS(DISPATCH_VOID, DISPATCH_STRING, DISPATCH_STRING_STRING)
    }
#undef DISPATCH_BINARY
#undef DISPATCH_UNARY
#undef DISPATCH_UINT64_TID
#undef DISPATCH_BOOL_UINT
#undef DISPATCH_STRING_STRING
#undef DISPATCH_STRING
#undef DISPATCH_NUMBER
#undef DISPATCH_UINT
#undef DISPATCH_BOOL
#undef DISPATCH_VOID
#undef DISPATCH
}

void Visitor::visit_children(WeakStack_Entry *apWeakStack_Entry) {
    visit_item(apWeakStack_Entry->m_table);
}

void * MemoryManager::allocateNoHeader(unsigned __int64 size, AllocTypes type) {
    void * memory = externalAllocate(0, 0, size);
    if (memory) {
        m_used += size;
        m_highwatermark = m_highwatermark > m_used ? m_highwatermark : m_used;
    }
    return memory;
}

CompilerFuncObject::CompilerFuncObject(lua_State *state, LookaheadReader &reader, CompilerFuncArg *argument)
    : m_reader(state, LookaheadReader::reader, &reader), m_compilerState(state), m_lexer(state, m_reader, argument->m_chunkName, &m_compilerState), m_generator(state, &m_compilerState, *argument->m_options), m_preprocessor(state, &m_generator, argument->m_options, &m_compilerState), m_acceptor(getAcceptor(argument)), m_parser(state, &m_lexer, m_acceptor, &m_compilerState) {}

int math_min(lua_State *state) {
    int count = hksi_lua_gettop(state);
    float result = luaL_checknumber(state, 1);

    for (int i = 2; i <= count; ++i) {
        float x = luaL_checknumber(state, i);
        if (x < result)
            result = x;
    }

    hksi_lua_pushnumber(state, result);
    return 1;
}

static int coroutine_setname(lua_State *state) {
    lua_State * coroutine = state;
    if (hksi_lua_isthread(state, 1)) {
        coroutine = hksi_lua_tothread(state, 1);
        hksi_lua_remove(state, 1);
    }
    hks_setname(coroutine, luaL_checklstring(state, -1, 0));
    return 0;
}

void * tryGetMemoryNoHeader(lua_State *state, unsigned __int64 size, AllocTypes type) { return getMemoryGeneric<getMemoryNoHeaderAllocator, false>(state, size, type); }

void CodeGenerator::onParseEnd() {
    closeFunction();
    m_parseResult = getTopFun().m_method;
    getTopFun().popConstantsHash();
    m_fungenStack.destructDecrement();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int hksDefaultPanic(lua_State *state) {
    const char * message = lua_tostring(state, -1);
    void (*log)(lua_State *, const char *, ...) = state->m_global->m_logFunction;
    lua_State * root = state->m_global->m_root;
    log(state, "Havok Script Panic - Main State: %s - State name: %s\n\n", hks_getname(root), hks_getname(root));
    log(state, "Unprotected error (%s)\n\n", message);
    log(state, "Full Traceback:\n\n");

    lua_Debug debug;
    for (int level = 1; lua_getstack(state, level, &debug); ++level) {
        if (!debug.name)
            debug.name = "?";
        lua_getinfo(state, "Snlu", &debug);
        log(state, "Function %s() %s Line %d\n", debug.name, debug.short_src, debug.currentline);
        int n = 1;
        const char * local = lua_getlocal(state, &debug, n);
        while (local) {
            hksL_tostring(state, -1);
            log(state, "    Local %2d: %s = %s\n", n, local, lua_tostring(state, -1));
            lua_pop(state, 1);
            ++n;
            local = lua_getlocal(state, &debug, n);
        }
    }
    __debugbreak();
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void BytecodeWriter::dumpSize(unsigned __int64 value) {
    unsigned __int64 written = m_swapEndian ? endianSwap(value) : value;
    dumpBlock(&written, sizeof(written));
}

void GettableProfiler::dump(lua_State *state, void (*log)(lua_State *, const char *, ...)) {
    log(state, "[%10llu] %s\n", opcodeFrequency(), m_opcodeName);
    for (unsigned int i = 0; static_cast<int>(i) < 14; ++i) {
        if (m_operandTypeFreq.m_children[i]) {
            for (int k = 0; k < 14; ++k) {
                unsigned __int64 frequency = m_operandTypeFreq.m_children[i]->m_freq[k];
                if (frequency)
                    log(state, "\t\t%s(#mt = %llu)[%s] (%llu)\n", hksi_lua_typename(state, static_cast<int>(i) - 1), m_operandTypeFreq.m_mtFreq[i], hksi_lua_typename(state, k - 1), frequency);
            }
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignNil(LuaState *apLuaState) {
    ChangeState(apLuaState);
    m_object.t = 0;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

HksObject * CallStack::getTop(lua_State *state, int level) const {
    if (level == state->m_callStack.getLevel())
        return state->m_apistack.top;
    return getBase(state, level + 1) - (static_cast<__int64>(m_records[level].m_numVarargs) + 1);
}

InternString * StringTable::intern_inplace(lua_State *state, InternString *string, unsigned __int64 length) {
    const char * data = string->getData();
    unsigned int hash = stringHash(data, length);
    string->init(length, hash);
    return real_intern_inplace(state, string, data, length, hash);
}

void Visitor::visit_children(GarbageCollector::WeakStack &stack) {
    for (int i = 0; i < stack.m_numEntries; ++i)
        visit_item(&stack.m_storage[i]);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

unsigned __int64 hksf_fwrite(const void *data, unsigned __int64 size, unsigned __int64 count, HksFile *file) {
    return fwrite(data, size, count, reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void netTransportTCPIP::SetupListeningSocket() {
    m_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (isInvalidSocket(m_sock)) {
        m_errorCode = TCPIP_SOCK_ALLOC_FAILED;
        m_status = SETUP_FAILED;
        return;
    }
    if (setNonBlocking() || bindImpl(m_sock, m_port) || listen(m_sock, SOMAXCONN)) {
        resetSocket();
        m_errorCode = TCPIP_SOCK_BIND_FAILED;
        m_status = SETUP_FAILED;
    }
}

// The steps are not counted when the collector stops here, since it then begins with a new limit.
inline void GarbageCollector::decrementCheckIncrement(int steps, VisitData_Header *visitData) {
    int stepsLeft = m_stepsLeft - steps;
    if (stepsLeft < m_target)
        yield(visitData);
    m_stepsLeft = stepsLeft;
}

void StructProto::enableBacking() {
    m_hasBacking = 1;
}

// The breakpoints of a method are valid as long as one of the methods with this line exists.
int BreakpointList::ValidateContainedBreakpoints(bool added, Method *method) {
    int found = 0;
    for (Breakpoint * breakpoint = m_first; breakpoint; breakpoint = breakpoint->getNextInChain()) {
        if (breakpoint->containedInMethod(method)) {
            if (added) {
                breakpoint->addReference();
                m_parent->SendValidateBreakpoint(breakpoint, added);
                found = 1;
            } else {
                breakpoint->removeReference();
                if (breakpoint->getRefCount() > 0) {
                    found = 1;
                } else {
                    m_parent->SendValidateBreakpoint(breakpoint, false);
                    found = 1;
                }
            }
        }
    }
    return found;
}

static int os_clockpersecond(lua_State *state) {
    hksi_lua_pushnumber(state, static_cast<float>(CLOCKS_PER_SEC));
    return 1;
}

void BytecodeWriter::writeAlignmentBytes() {
    dumpBlock("_______", (m_offset + 3 & ~0x3) - m_offset);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignNumber(LuaState *state, const float value) {
    ChangeState(state);
    hks_obj_newnumber(value, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

// The string itself becomes the entry, unless there is already an equal one.
InternString * StringTable::real_intern_inplace(lua_State *state, InternString *string, const char *data, unsigned __int64 length, unsigned int hash) {
    InternString * found = findItem(state, data, length, hash);
    if (found)
        return found;
    if (m_count + 1 > getSize() / 2)
        grow(state);
    if (!string)
        string = create_node(state, data, length, hash);
    ++m_count;
    insert(string, string->getHash());
    return string;
}

int StructProto::canAddSlot() const {
    return m_slotsSize < 224 ? 1 : 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

unsigned __int64 hksf_fread(void *data, unsigned __int64 size, unsigned __int64 count, HksFile *file) {
    return fread(data, size, count, reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void HeapVisualizer::pre(HksClosure *closure) {
    print_object_start(closure, "HksClosure");
    write("\t\t<upvalues count=\"%d\" />\n", closure->m_method->num_upvals);
    print_link(closure->m_method, "method");
    for (int i = 0; i < closure->m_method->num_upvals; ++i) {
        HksObject * object = closureGetUpValue(closure, i)->loc;
        if (heavy(*object))
            print_link(object->v.ptr, "upvalue");
    }
    if (closure->m_env != m_root->globals.v.table)
        print_link(closure->m_env, "environment");
    write("\t</object>\n");
}

void Visitor::visit_children(GarbageCollector::GreyStack &arGreyStack) {
    for (unsigned __int64 i = 0; i < arGreyStack.m_numEntries; ++i) {
        HksObject *pStorage = arGreyStack.m_storage;
        target(pStorage[i]);
        pre(pStorage[i]);
        visit_children(pStorage[i]);
        post(pStorage[i]);
    }
}

static int coroutine_getname(lua_State *state) {
    lua_State * coroutine = state;
    if (hksi_lua_gettop(state) > 0) {
        luaL_argcheck(state, hksi_lua_isthread(state, 1), 1, "coroutine expected");
        coroutine = hksi_lua_tothread(state, 1);
        hksi_lua_remove(state, 1);
    }
    hksi_lua_pushstring(state, hks_getname(coroutine));
    return 1;
}

static void bitmap_negate(unsigned int *bitmap, const unsigned int *other) {
    for (int i = 0; i < 8; ++i)
        bitmap[i] = ~other[i];
}

void Serializer::unpersistTable() {
    unsigned __int64 hashSize = readKsSize();
    unsigned __int64 arraySize = readKsSize();
    hksi_lua_createtable(m_state, static_cast<int>(arraySize), static_cast<int>(hashSize));
    createUnpersistReference();
    unpersistNext();
    hksi_lua_setmetatable(m_state, -2);
    for (;;) {
        unpersistNext();
        if (hksi_lua_isnil(m_state, -1)) {
            hksi_lua_pop(m_state, 1);
            break;
        }
        unpersistNext();
        hksi_lua_rawset(m_state, -3);
    }
}

static int toIntIndex(const HksObject *object) {
    int index;
    if (objectType(object) == TNUMBER && hks_getIntegerValue(object->v.number, index))
        return index;
    return -1;
}

static void swap(lua_State *state, int i, int j) {
    hksi_lua_rawseti(state, 1, i);
    hksi_lua_rawseti(state, 1, j);
}

void MemoryManager::release(void *data, unsigned __int64 size, AllocTypes) {
    m_used -= size;
    m_allocator(m_allocatorUd, data, size, 0);
}

void Parser::parseForBody() {
    m_acceptor->onForBody();
    checkExpectedToken(0x400003);
    m_acceptor->onForBodyStart();
    parseBlock();
    m_acceptor->onForBodyEnd();
}

// Without names to strip the code goes to the generator directly.
inline CompilerParseAcceptor * CompilerFuncObject::getAcceptor(CompilerFuncArg *argument) {
    if (argument->m_options->getStripSize())
        return &m_preprocessor;
    return &m_generator;
}

int math_modf(lua_State *state) {
    float integral;
    float fraction = modff(luaL_checknumber(state, 1), &integral);
    hksi_lua_pushnumber(state, integral);
    hksi_lua_pushnumber(state, fraction);
    return 2;
}

template <class T>
void BytecodeWriter::dumpVector(const T *vector, unsigned __int64 size, int align) {
    dumpSize(size);
    if (align)
        writeAlignmentBytes();
    if (m_swapEndian) {
        for (; size; --size, ++vector) {
            T value = endianSwap(*vector);
            dumpBlock(&value, sizeof(value));
        }
    } else {
        dumpBlock(vector, size * sizeof(T));
    }
}

void CodeGenerator::onStatementStart() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignString(LuaState *state, const char *value) {
    ChangeState(state);
    lua_State * cstate = GetCState();
    lua_pushstring(cstate, value);
    hks_obj_pop(cstate, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int StructProto::checkNewSlotName(InternString *apInternString) const {
    for (unsigned __int64 i = 0; i < m_slotsSize; ++i) {
        if (m_slots[i].getName() == apInternString)
            return 0;
    }
    return 1;
}

static int os_rawclock(lua_State *state) {
    hksi_lua_pushinteger(state, clock());
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_fflush(HksFile *file) {
    if (file)
        return fflush(reinterpret_cast<FILE *>(file->m_file));
    return fflush(0);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int io_close(lua_State *state) {
    if (hksi_lua_gettop(state) == 0)
        getDefaultFile(state, 2);
    return io_close_file(state);
}

HksObject call_meta_two(lua_State *state, HksObject handler, const HksObject *a, const HksObject *b) {
    const HksObject function = handler;
    const HksObject objectA = *a;
    const HksObject objectB = *b;
    hksi_lua_checkstack(state, 3);
    S_API_STACK_PUSH(state, function, objectA, objectB);
    hksi_lua_call(state, 2, 1);
    return S_API_STACK_POP(state);
}

void Visitor::visit_children(HksGlobal *global) {
    visit_item(global->m_memory);
    visit_item(global->m_collector);
    visit_item(global->m_stringTable);
    visit_item(global->m_registry);
    visit_item(static_cast<UserData *>(global->m_userDataList.getStart()));
    visit_item(global->m_root);
    visit_item(global->m_structProtoByName);
    if (global->m_protoList.m_protoAllocSize > 0)
        visit_item(global->m_protoList);
    visit_item(global->m_luaplusObjectList);
}

void CodeGenerator::onStatementEnd() {
    CodeGenerator::FunctionGenerationState &kTopFun = getTopFun();
    getTopFun().m_firstFreeReg = kTopFun.m_numActiveLocals;
}

static int base_setmetatable(lua_State *state) {
    hksL_checktable(state, 1);
    luaL_argcheck(state, hksi_lua_istable(state, 2) || hksi_hks_isstruct(state, 2) || hksi_lua_isnil(state, 2), 2, "nil or table/struct expected");
    if (luaL_getmetafield(state, 1, "__metatable"))
        return luaL_error(state, "cannot change the metatable");
    hksi_lua_settop(state, 2);
    hksi_lua_setmetatable(state, 1);
    return 1;
}

HksObject * CallStack::getFunction(lua_State *state, int level) const { return getBase(state, level) - 1; }

void DebugInstance::loadNamedString(lua_State *state, const char *string, unsigned __int64 length, const char *name, char *newName, unsigned __int64 newNameSize) {
    ++m_DebuggerLevel;
    if (m_DebuggerLevel == 1)
        m_activeState = state;
    m_owner->OnLoadNamedString(this, string, length, name, newName, newNameSize);
    --m_DebuggerLevel;
    if (m_DebuggerLevel == 0)
        m_activeState = 0;
}

void Debugger::OnRuntimeProfileStats(DebugInstance *apDebugInstance, DebugInstance::RuntimeProfilerStats *apRuntimeProfilerStats) {
    OnRuntimeProfileStatsCallBack(apDebugInstance, apRuntimeProfilerStats);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_addvalue(luaL_Buffer *apLuaL_Buffer) {
    hksi_luaL_addvalue(apLuaL_Buffer);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignThread(LuaState *state) {
    ChangeState(state);
    lua_State * cstate = GetCState();
    lua_newthread(cstate);
    hks_obj_pop(cstate, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void MemoryManager::initializeSweep() {
    m_sweepList.setList(m_allocationList);
    m_lastKeptChunk = m_sweepList.getStartPrev();
}

static int bitmap_test(const unsigned int *bitmap, int character) { return (bitmap[static_cast<int>(static_cast<unsigned __int64>(character) >> 5)] >> (character & 31)) & 1; }

inline float OpcodeAdd::go(float a, float b) { return a + b; }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const char * getlocal(lua_State *state, lua_Debug *record, int n) {
    if (record->is_tail_call == 0) {
        const int level = record->callstack_level;
        if (level >= 0 && level <= state->m_callStack.getLevel() && n > 0) {
            if (state->m_callStack.isLua(state, level)) {
                const hksInstruction * pc = getPC(state, record);
                const char * name = getLuaLocal(state->m_callStack.getLuaFunction(state, level)->m_method, pc, n);
                if (name)
                    return name;
            }
            HksObject * object = state->m_callStack.getBase(state, level) + (n - 1);
            if (object < state->m_callStack.getTop(state, level))
                return "(*temporary)";
        }
    }
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int io_gc(lua_State *state) {
    io_file_handle * handle = static_cast<io_file_handle *>(luaL_checkudata(state, 1, "FILE*"));
    if (handle->f) {
        if (handle->type == NOCLOSE)
            hksf_fclose(handle->f, false);
        else
            io_close_file(state);
    }
    return 0;
}

unsigned __int64 GettableProfiler::opcodeFrequency() const { return m_operandTypeFreq.count(); }

void CodeGenerator::onMkStructStart(InternString *apInternString) {
    if (m_settings.isEmitStruct() != 0) {
        const StructProto *pFindProto = StructUtil::findProto(m_state, apInternString);
        if (!pFindProto)
            signalError("Attempt to reference an undefined structure '%s'.", apInternString);
        m_mkStructProto = pFindProto;
    }
}

void Parser::parseForNumeric(InternString *iterator, InternString *type, const unsigned int line) {
    m_acceptor->onForNumericStart(line);
    if (type)
        m_acceptor->onForNumericIteratorTyped(iterator, type);
    else
        m_acceptor->onForNumericIterator(iterator);
    checkExpectedToken('=');
    m_acceptor->onForNumericInitValueStart();
    parseSingleExpression();
    m_acceptor->onForNumericInitValueEnd();
    checkExpectedToken(',');
    m_acceptor->onForNumericLimitValueStart();
    parseSingleExpression();
    m_acceptor->onForNumericLimitValueEnd();
    if (testNext(m_lexer, ',')) {
        m_acceptor->onForNumericStepValueStart();
        parseSingleExpression();
        m_acceptor->onForNumericStepValueEnd();
    } else {
        m_acceptor->onForNumericDefaultStep();
    }
    parseForBody();
    m_acceptor->onForNumericEnd();
}

inline float OpcodeSub::go(float a, float b) { return a - b; }

void CodeGenerator::onExpressionStart() {}

CompilerStateInterface *Preprocessor::setStateInterface(CompilerStateInterface *apCompilerStateInterface) {
    CompilerStateInterface *pStateInterface = m_stateInterface;
    m_stateInterface = apCompilerStateInterface;
    m_nextAcceptor->setStateInterface(apCompilerStateInterface);
    return pStateInterface;
}

inline float OpcodeMul::go(float a, float b) { return a * b; }

// The slots come first, then the entries of the backing table.
HksObject StructInst::getNext(HksObject *key) const {
    const StructProto * proto = getProto();
    unsigned __int64 index;
    int type = objectType(key);
    if (type == TNIL) {
        index = 0;
    } else {
        if (type != TSTRING)
            goto backTable;
        const StructSlot * slot = proto->findSlot(key->v.str);
        if (!slot)
            goto backTable;
        index = slot->getSlotIndex() + 1;
    }
    for (; index < proto->getSlotsSize(); ++index) {
        const StructSlot * slot = proto->getSlot(static_cast<unsigned char>(index));
        if (!slot->isSpecial() && getValueType(slot) != TNIL) {
            key->v.str = slot->getName();
            key->t = TSTRING;
            return getAsRegister(slot);
        }
    }
    key->t = TNIL;
backTable:
    if (getBackTable())
        return getBackTable()->getNext(key);
    return NilValue;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksFile * hksf_popen(const char *command, const char *mode, lua_Alloc allocator, void *userData) {
    HksFile * file = allocateFile(allocator, userData);
    file->m_file = reinterpret_cast<_iobuf *>(_popen(command, mode));
    return file;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

bool CallStack::isLua(lua_State *apLua_State, int aiValue) const {
    return (getFunction(apLua_State, aiValue)->t & 0xF) == 9;
}

inline float OpcodeDiv::go(float a, float b) { return a / b; }

static int math_pow(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    float y = luaL_checknumber(state, 2);
    hksi_lua_pushnumber(state, powf(x, y));
    return 1;
}

inline float OpcodeMod::go(float a, float b) { return a - floorf(a / b) * b; }

int os_exit(lua_State *state) {
    exit(luaL_optinteger(state, 1, EXIT_FAILURE));
}

inline float OpcodePow::go(float a, float b) { return powf(a, b); }

void GettableProfiler::destroy(lua_State *state) { m_operandTypeFreq.destroy(state); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_argcheck(lua_State *apLua_State, int aiValue, int aiValue2, const char *apString) {
    if (aiValue == 0)
        luaL_argerror(apLua_State, aiValue2, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline float OpcodeUnm::go(float a, float) { return -a; }

void CodeGenerator::onExpressionEnd() {}

void MemoryManager::SweepChunk(ChunkHeader *chunk) {
    const AllocTypes type = chunk->getType();
    const unsigned __int64 size = chunk->getSize();
    switch (type) {
    case Alloc_Table_Hdr: {
        HashTable * table = static_cast<HashTable *>(chunk);
        if (table->getHashPart())
            release(HashTable::hashNodesToAllocation(table->getHashPart(), table->getHashSize()), HashTable::getHashPartBytes(table->getHashSize()), Alloc_Table_Hash);
        if (table->getArrayPart())
            release(table->getArrayPart(), table->getArraySize() * sizeof(HksObject), Alloc_Table_Array);
        break;
    }
    case Alloc_IFunction_Hdr: {
        Method * method = static_cast<Method *>(chunk);
        if (method->instructions.data && !(method->m_flags & 8))
            release(const_cast<hksInstruction *>(method->instructions.data), method->instructions.size * sizeof(hksInstruction), Alloc_IFunction_Instructions);
        if (method->constants.data)
            release(method->constants.data, method->constants.size * sizeof(HksObject), Alloc_IFunction_Constants);
        if (method->children.data)
            release(method->children.data, method->children.size * sizeof(Method *), Alloc_IFunction_Children);
        if (method->m_debug)
            release(method->m_debug, Method::sizeofDebugInfo(method->m_debug), Alloc_IFunction_Debug_LineInfo);
        break;
    }
    case Alloc_State: {
        lua_State * state = static_cast<lua_State *>(chunk);
        if (state->m_apistack.bottom)
            release(state->m_apistack.bottom, state->m_apistack.allocatedSize(), Alloc_State_APIStack);
        if (state->m_callStack.getFirstRecord())
            release(state->m_callStack.getFirstRecord(), state->m_callStack.getAllocatedSize(), Alloc_State_CallStack);
        break;
    }
    }
    release(chunk, size, type);
}

HksObject gettable_event_outofline_table(lua_State *state, HksObject object, const HksObject *key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = RegTable(object)->m_meta;
    if (!metatable)
        return NilValue;
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        return NilValue;
    return gettable_event_outofline_tail(state, object, key, pc, handler, level);
}

void Debugger::OnLuaException(DebugInstance *instance, const int error, const char *message) {
    lua_State * state = instance->State();
    Debugger_manageEntryPC entryPC(this, state);
    lua_Debug record;
    hksi_lua_getstack(state, 0, &record);
    hksi_lua_getinfo(state, "nSlu", &record);
    HandleCallBackAction(instance, OnLuaExceptionCallBack(instance, record.short_src, record.currentline, error, message));
}

HksClosure *CallStack::getLuaFunction(lua_State *apLua_State, int aiValue) const {
    return reinterpret_cast<HksClosure *>(getFunction(apLua_State, aiValue)->v.cClosure);
}

void DebugInstance::FileLoadEvent(lua_State *state, const char *file) {
    if (m_DebuggerLevel <= 0) {
        m_activeState = state;
        ++m_DebuggerLevel;
        m_owner->OnFileLoad(this, file);
        --m_DebuggerLevel;
        m_activeState = 0;
    }
}

void HeapVisualizer::pre(Method *method) {
    print_object_start(method, "Method");
    const Method::DebugInfo * debug = method->m_debug;
    const char * name = "unnamed";
    const char * source = "unknown";
    if (debug) {
        name = debug->name->getData();
        source = debug->source->getData();
    }
    write("\t\t<name>%s</name>\n", name);
    write("\t\t<source>");
    print_label(source);
    write("</source>\n");
    for (unsigned int i = 0; i < method->children.size; ++i)
        print_field_link(i + 3, method->children.data[i], false);
    write("\t</object>\n");
}

// A perfect hash: every keyword gets a number of its own.
unsigned int TrivialHash::hashString(const char *string, const unsigned __int64 length) {
    unsigned int hash = m_hashSeed;
    for (unsigned __int64 i = 0; i < length; ++i)
        hash ^= string[i] + (hash << 5) + (hash >> 2);
    unsigned __int64 mixed = hash;
    mixed >>= 29;
    mixed ^= hash;
    mixed >>= 1;
    mixed ^= hash;
    return static_cast<unsigned int>(mixed % m_tokensSize);
}

// The lexer is further on already, so the text comes from the token that was kept.
void Preprocessor::PreprocessorStateProxy::pushTokenText(const CompilerToken &token) {
    char text[129];
    switch (token.getId()) {
    case CompilerTokens::TK_NUMBER: {
        hksi_lua_pushnumber(m_state, token.getNumber());
        hksi_lua_pushstring(m_state, hksi_lua_tostring(m_state, -1));
        hksi_lua_remove(m_state, -2);
        break;
    }
    case CompilerTokens::TK_NAME:
    case CompilerTokens::TK_STRING:
        hksi_lua_pushstring(m_state, token.getStr()->getData());
        break;
    default:
        token.toString(text, 128);
        hksi_lua_pushstring(m_state, text);
        break;
    }
}

int BreakpointList::OnMethodAdded(Method *apMethod) {
    return ValidateContainedBreakpoints(true, apMethod);
}

int math_rad(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, x * (3.14159265358979323846f / 180.0f));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

template <class Key, int RAW>
LuaObject LuaObject::GetByType(const Key key) const {
    lua_State * state = GetCState();
    lua_checkstack(state, 2);
    LPCD::Push(state, *this);
    LPCD::Push(state, key);
    if (RAW)
        lua_rawget(state, -2);
    else
        lua_gettable(state, -2);
    LuaObject result(m_state, -1);
    lua_pop(state, 2);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void CodeGenerator::onSubexpressionStart() {}

void InstructionProfiler::initialize(lua_State *state) {
    for (int i = 0; i < HKS_OPCODE_MAX; ++i) {
        if (i != HKS_OPCODE_GETTABLE)
            m_opcodes[i] = new (getMemoryExternal(state, sizeof(FrequencyProfiler))) FrequencyProfiler(s_opcodeDesc[i].m_name);
        else
            m_opcodes[i] = new (getMemoryExternal(state, sizeof(GettableProfiler))) GettableProfiler(s_opcodeDesc[i].m_name);
    }
}

InternString * StringTable::internPinned(lua_State *state, const char *data, unsigned __int64 length) {
    InternString * string = intern(state, data, length);
    if (!string->isStatic())
        m_pinnedStrings->pin(string);
    return string;
}

void BytecodeWriter::dumpString(InternString *string) {
    const char * data = string ? string->getData() : 0;
    if (!data) {
        dumpSize(0);
        return;
    }
    unsigned __int64 size = string->getLength() + 1;
    dumpSize(size);
    dumpBlock(data, size);
}

int CallStack::getTailCallDepth(int aiValue) const {
    return m_records[aiValue].m_tailCallDepth;
}

int netTransportTCPIP::Disconnect() {
    resetSocket();
    SetupListeningSocket();
    m_status = netTransport::NO_CLIENT;
    return -1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const luaL_Reg coroutineFunctions[] = {
    {"create", coroutine_create},
    {"resume", coroutine_resume},
    {"running", coroutine_running},
    {"status", coroutine_status},
    {"wrap", coroutine_wrap},
    {"yield", coroutine_yield},
    {"getname", coroutine_getname},
    {"setname", coroutine_setname},
    {0, 0},
};

int luaopen_coroutine(lua_State * state) {
    hksL_register(state, "coroutine", coroutineFunctions, 1);
    return 1;
}

int hksi_luaL_argerror(lua_State *state, int narg, const char *message) {
    lua_Debug debug;
    if (!hksi_lua_getstack(state, 0, &debug))
        return hksi_luaL_error(state, "bad argument #%d (%s)", narg, message);
    hksi_lua_getinfo(state, "n", &debug);
    if (!debug.name)
        debug.name = "?";
    else if (strcmp(debug.name, "method") == 0)
        --narg;
    return hksi_luaL_error(state, "bad argument #%d to '%s' (%s)", narg, debug.name, message);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onMkStructEnd() {}

void Serializer::unpersistMethod() {
    unsigned int tag = readInt();
    if (tag == SERIALIZER_REFERENCE) {
        unpersistReference();
    } else {
        HksCompilerSettings settings = m_state->m_global->m_compilerSettings;
        if (m_state->m_global->m_bytecodeSharingMode != HKS_BYTECODE_SHARING_OFF)
            settings.setBytecodeSharingFormat(HksCompilerSettings::BYTECODE_REFERENCED);
        if (hksi_hks_load(m_state, settings, readCharacter, this, "HksReload"))
            hksi_luaL_error(m_state, "Error reloading function");
        createUnpersistReference();
    }
}

int BreakpointList::OnMethodRemoved(Method *apMethod) {
    return ValidateContainedBreakpoints(false, apMethod);
}

static const char * const s_gcnames[] = {"stop", "restart", "collect", "count", "setstepmul", "setpause", "step", 0};
static const int s_gctypes[] = {LUA_GCSTOP, LUA_GCRESTART, LUA_GCCOLLECT, LUA_GCCOUNT, LUA_GCSETSTEPMUL, LUA_GCSETPAUSE, LUA_GCSTEP};

static int base_collectgarbage(lua_State * state) {
    int operation = luaL_checkoption(state, 1, "collect", s_gcnames);
    int data = luaL_optinteger(state, 2, -1);
    int result = lua_gc(state, s_gctypes[operation], data);
    switch (s_gctypes[operation]) {
    case LUA_GCCOUNT:
        hksi_lua_pushnumber(state, static_cast<float>(result) + static_cast<float>(lua_gc(state, LUA_GCCOUNTB, 0)) / 1024.0f);
        return 1;
    case LUA_GCSTEP:
        hksi_lua_pushboolean(state, result);
        return 1;
    default:
        hksi_lua_pushinteger(state, result);
        return 1;
    }
}

static void quicksort(lua_State *state, int first, int last, int noFunction) {
    if (first >= last)
        return;

    hksi_lua_rawgeti(state, 1, first);
    hksi_lua_rawgeti(state, 1, last);
    if (lessthan(state, -1, -2, noFunction))
        swap(state, first, last);
    else
        hksi_lua_settop(state, -3);
    if (last - first == 1)
        return;

    int middle = (first + last) / 2;
    hksi_lua_rawgeti(state, 1, first);
    hksi_lua_rawgeti(state, 1, middle);
    if (lessthan(state, -2, -1, noFunction)) {
        hksi_lua_remove(state, -2);
        hksi_lua_rawgeti(state, 1, last);
        if (lessthan(state, -2, -1, noFunction))
            hksi_lua_settop(state, -3);
        else
            swap(state, middle, last);
    } else {
        swap(state, first, middle);
    }
    if (last - first == 2)
        return;

    hksi_lua_rawgeti(state, 1, middle);
    int i = first + 1;
    int j = last - 1;
    while (i <= j) {
        hksi_lua_rawgeti(state, 1, i);
        while (lessthan(state, -1, -2, noFunction)) {
            hksi_lua_settop(state, -2);
            hksi_lua_rawgeti(state, 1, ++i);
        }
        hksi_lua_rawgeti(state, 1, j);
        while (lessthan(state, -3, -1, noFunction)) {
            hksi_lua_settop(state, -2);
            hksi_lua_rawgeti(state, 1, --j);
        }
        if (i <= j) {
            if (i != j)
                swap(state, i, j);
            else
                hksi_lua_settop(state, -3);
            ++i;
            --j;
        } else {
            hksi_lua_settop(state, -3);
        }
    }
    hksi_lua_settop(state, -2);
    quicksort(state, first, j, noFunction);
    quicksort(state, i, last, noFunction);
}

void CodeGenerator::onUnaryOperatorStart(unsigned int auiValue) {}

void GarbageCollector::initVisitStack() {
    const unsigned int SIZE = 32;
    while ((m_resumeStack.m_storage = static_cast<ResumeData_Entry *>(m_memory->allocateNoHeader(SIZE * sizeof(ResumeData_Entry), Alloc_GC_VisitStack))) == 0)
        OutOfMemoryError(m_mainState, SIZE * sizeof(ResumeData_Entry));
    memset(m_resumeStack.m_storage, 0, SIZE * sizeof(ResumeData_Entry));
    m_resumeStack.m_numEntries = 0;
    m_resumeStack.m_numAllocated = SIZE;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksFile * hksf_wrapFileHandle(_iobuf *handle, lua_Alloc allocator, void *userData) {
    HksFile * file = allocateFile(allocator, userData);
    file->m_file = handle;
    return file;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int math_random(lua_State *state) {
    float r = static_cast<float>(rand() % RAND_MAX) / static_cast<float>(RAND_MAX);
    int count = hksi_lua_gettop(state);

    if (count == 0) {
        hksi_lua_pushnumber(state, r);
    } else if (count == 1) {
        float upper = static_cast<float>(luaL_checkinteger(state, 1));
        luaL_argcheck(state, 1.0f <= upper, 1, "interval is empty");
        hksi_lua_pushnumber(state, floorf(r * upper) + 1.0f);
    } else if (count >= 2) {
        float lower = static_cast<float>(luaL_checkinteger(state, 1));
        float upper = static_cast<float>(luaL_checkinteger(state, 2));
        luaL_argcheck(state, lower <= upper, 2, "interval is empty");
        hksi_lua_pushnumber(state, floorf(r * (upper - lower + 1.0f)) + lower);
    }

    return 1;
}

const hksInstruction * CallStack::getPC(lua_State *state, int level) const {
    if (isLua(state, level) && level != -1) {
        if (level == m_hook_level)
            return m_hook_return_addr;
        if (level == getLevel())
            return m_current_lua_pc;
        const hksInstruction * pc = m_records[level + 1].m_returnAddress;
        if (pc) {
            // The return address is behind the call.
            if (pc == state->m_callStack.getLuaFunction(state, level)->m_method->instructions.data)
                return pc;
            return pc - 1;
        }
    }
    return 0;
}

void CodeGenerator::signalSlotUnreadable(const StructProto *proto, InternString *name) {
    char message[1024];
    hkss_stringPrint(message, sizeof(message), "Cannot index instances of '%s' with '%s'", proto->getName()->getData(), name->getData());
    signalError(message);
}

int TrivialHash::tokenHashmapInit(unsigned int hash) {
    for (unsigned __int64 i = 0; i < m_tokensSize; ++i) {
        const char * token = CompilerLexer::c_tokenNames[i];
        if (hashString(token, strlen(token)) == hash)
            return static_cast<int>(i);
    }
    *static_cast<char *>(0) = 0;
    return 0;
}

int os_remove(lua_State *state) {
    const char * fileName = luaL_checklstring(state, 1, 0);
    if (hksf_remove(fileName)) {
        hksi_lua_settop(state, 0);
        hksi_lua_pushnil(state);
        pushstrerror(state, fileName);
        return 3;
    }
    hksi_lua_settop(state, 0);
    hksi_lua_pushboolean(state, 1);
    return 1;
}

void DebugInstance::OnRegister(lua_State *state) {
    ++m_DebuggerLevel;
    m_activeState = state;
    m_owner->OnRegisterCallBack(this);
    --m_DebuggerLevel;
    m_activeState = 0;
}

int BytecodeReader::Reader::readInt(int &value) { return readVars(reinterpret_cast<char *>(&value), sizeof(value), sizeof(value)); }

void CodeGenerator::onUnaryOperatorEnd(unsigned int auiValue) {
    emitPrefixCode(auiValue);
}

Breakpoint * Breakpoint::Create(Debugger *debugger, const char *file, int line) {
    Breakpoint * breakpoint = static_cast<Breakpoint *>(debugger->Allocate(0, 0, sizeof(Breakpoint)));
    hkss_stringCopy(breakpoint->m_file, sizeof(breakpoint->m_file), file);
    breakpoint->m_expression[0] = '\0';
    breakpoint->m_next = 0;
    breakpoint->m_nextInChain = 0;
    breakpoint->m_coroutine = 0;
    breakpoint->m_targetHitCount = 0;
    breakpoint->m_hitCount = 0;
    breakpoint->m_line = line;
    breakpoint->m_refCount = 0;
    breakpoint->m_bpState = NEW;
    breakpoint->m_hitCountExpression = HITCOUNT_DISABLED;
    return breakpoint;
}

StringPinner * StringTable::pushPinnedStack(lua_State *state) {
    void * memory = tryGetMemoryNoHeader(state, sizeof(StringPinner), Alloc_String_Pinner);
    if (memory)
        m_pinnedStrings = new (memory) StringPinner(state, m_pinnedStrings);
    return static_cast<StringPinner *>(memory);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_obj_getmetatable(lua_State *state, const HksObject *object, HksObject *result) {
    Metatable * metatable = getmetatable(state, object);
    if (!metatable)
        return 0;
    if (metatable->isStruct()) {
        result->t = TSTRUCT;
        result->v.tstruct = metatable->toStruct();
    } else {
        result->t = TTABLE;
        result->v.table = metatable->toTable();
    }
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int debug_getlocal(lua_State *state) {
    int arg;
    lua_State * thread = getThread(state, arg);
    lua_Debug record;
    int level = luaL_checkinteger(state, arg + 1);
    int index = luaL_checkinteger(state, arg + 2);
    if (level < 0)
        return 0;
    if (!lua_getstack(thread, level, &record))
        return luaL_argerror(state, arg + 1, "level out of range");
    const char * name = lua_getlocal(thread, &record, index);
    if (!name)
        return 0;
    hksi_lua_xmove(thread, state, 1);
    hksi_lua_pushlstring(state, name, strlen(name));
    hksi_lua_insert(state, -2);
    return 2;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_feof(HksFile *file) {
    return feof(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void netTransportTCPIP::Shutdown() {
    if (m_status > SETUP_FAILED) {
        if (m_status == HAVE_CLIENT)
            shutdown(m_sock, SD_BOTH);
        resetSocket();
        m_status = NOT_SETUP;
        return;
    }
    m_status = NOT_SETUP;
}

int BytecodeReader::Reader::readNumber(float &value) { return readVars(reinterpret_cast<char *>(&value), sizeof(value), sizeof(value)); }

void BytecodeWriter::dumpInstructions(const Method *method) {
    if (m_state->m_global->m_bytecodeSharingMode == HKS_BYTECODE_SHARING_OFF) {
        dumpVector(method->instructions.data, method->instructions.size, 1);
        return;
    }
    dumpSize(method->instructions.size);
    dumpSize(reinterpret_cast<unsigned __int64>(method->instructions.data));
}

void CodeGenerator::onInfixOperatorStart(unsigned int auiValue) {
    emitInfixCode(auiValue, getTopExp());
    getExpStack().increment();
}

void Visitor::visit_children(LuaPlus::LuaObject *apLuaObject) {
    visit_item(reinterpret_cast<lua_State *>(apLuaObject->m_state));
    target(apLuaObject->m_object);
    pre(apLuaObject->m_object);
    visit_children(apLuaObject->m_object);
    post(apLuaObject->m_object);
    visit_item(apLuaObject->m_next);
    visit_item(apLuaObject->m_prev);
}

int DebugInstance::DebugPrintEvent(lua_State *state, int count) {
    int nested = m_DebuggerLevel != 0;
    if (!nested)
        m_activeState = state;
    ++m_DebuggerLevel;
    int result = m_owner->OnPrint(this, count);
    --m_DebuggerLevel;
    if (!nested)
        m_activeState = 0;
    return result;
}

void Breakpoint::Destroy(Debugger *apDebugger) {
    apDebugger->Allocate(this, 1072, 0);
}

HksObject gettable_event_outofline_struct(lua_State *state, HksObject object, const HksObject *key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = RegStruct(object)->getMetatable();
    if (!metatable)
        return NilValue;
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        return NilValue;
    return gettable_event_outofline_tail(state, object, key, pc, handler, level);
}

int BytecodeReader::Reader::readUint64(unsigned __int64 &value) { return readVars(reinterpret_cast<char *>(&value), sizeof(value), sizeof(value)); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksf_clearerr(HksFile *file) {
    clearerr(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onInfixOperatorEnd(const unsigned int op) {
    ExpDescription & right = getExpStack().pop();
    emitPostfixCode(op, getTopExp(), right);
}

void InstructionProfiler::destroy(lua_State *state) {
    for (int i = 0; i < HKS_OPCODE_MAX; ++i) {
        m_opcodes[i]->destroy(state);
        if (i != HKS_OPCODE_GETTABLE)
            freeMemoryExternal(state, m_opcodes[i], sizeof(FrequencyProfiler));
        else
            freeMemoryExternal(state, m_opcodes[i], sizeof(GettableProfiler));
        m_opcodes[i] = 0;
    }
}

// The slots on the way to a field, in groups of three: the slot itself, or none, the meta slot, and the slot of the metamethod in the metatable.
// It is only known at run time when one of the types is not a structure.
CodeGenerator::StructChainResult CodeGenerator::resolveStructRead(const StructProto *proto, InternString *name, StructResolutionChain &chain, int emit) {
    StructChainResult result = SLOT_UNREACHABLE;
    const StructSlot * slot = proto->findSlot(name);
    if (slot) {
        if (!chain.m_chain.canPush()) {
            chain.m_resultType = TNONE;
            return SLOT_RUNTIME;
        }
        chain.m_chain.push(StructResolutionChain::Entry(proto, slot, 0));
        const HksObjectType type = getKnownType(slot);
        const StructProto * slotProto = 0;
        if (type == TSTRUCT)
            slotProto = slot->getProto(m_state);
        if (chain.m_resultType != TNONE) {
            chain.m_isConsistentTypes = chain.m_isConsistentTypes && chain.m_resultType == type;
            chain.m_isConsistentTypes = chain.m_isConsistentTypes && chain.m_resultProto == slotProto;
        }
        chain.m_resultProto = slotProto;
        chain.m_resultType = type;
        result = SLOT_FOUND;
    } else {
        if (proto->hasBacking()) {
            chain.m_resultType = TNONE;
            return SLOT_RUNTIME;
        }
        if (!proto->hasMeta()) {
            chain.m_resultType = TNONE;
            return SLOT_UNREACHABLE;
        }
        chain.m_chain.push(StructResolutionChain::Entry(proto, 0, 0));
    }

    if (proto->hasMeta()) {
        const StructSlot * metaSlot = proto->getMetaSlot();
        const unsigned __int64 size = chain.m_chain.getSize();
        const int isConsistentTypes = chain.m_isConsistentTypes;
        const HksObjectType resultType = chain.m_resultType;
        const StructProto * resultProto = chain.m_resultProto;
        if (!chain.m_chain.canPush()) {
            chain.m_resultType = TNONE;
            return SLOT_RUNTIME;
        }
        chain.m_chain.push(StructResolutionChain::Entry(proto, metaSlot, 1));
        if (metaSlot->getType() != TSTRUCT) {
            chain.m_resultType = TNONE;
            return SLOT_RUNTIME;
        }
        const StructProto * metaProto = metaSlot->getProto(m_state);
        const StructSlot * indexSlot = metaProto->findSlot(m_state, M_INDEX);
        if (indexSlot) {
            if (!chain.m_chain.canPush()) {
                chain.m_resultType = TNONE;
                return SLOT_RUNTIME;
            }
            chain.m_chain.push(StructResolutionChain::Entry(metaProto, indexSlot, 1));
            if (indexSlot->getType() != TSTRUCT) {
                chain.m_resultType = TNONE;
                return SLOT_RUNTIME;
            }
            const StructChainResult next = resolveStructRead(indexSlot->getProto(m_state), name, chain, emit);
            if (next == SLOT_FOUND)
                return next;
            if (next == SLOT_RUNTIME)
                return next;
            if (next == SLOT_UNREACHABLE) {
                for (unsigned __int64 extra = chain.m_chain.getSize() - size; extra > 0; --extra)
                    chain.m_chain.decrement();
                chain.m_isConsistentTypes = isConsistentTypes;
                chain.m_resultProto = resultProto;
                chain.m_resultType = resultType;
                return result;
            }
        } else {
            if (metaProto->hasBacking()) {
                chain.m_resultType = TNONE;
                return SLOT_RUNTIME;
            }
            for (unsigned __int64 extra = chain.m_chain.getSize() - size; extra > 0; --extra)
                chain.m_chain.decrement();
            chain.m_isConsistentTypes = isConsistentTypes;
            chain.m_resultProto = resultProto;
            chain.m_resultType = resultType;
            return result;
        }
    }
    return result;
}

static int profile_dummy(lua_State *state) { return 0; }

void StringTable::popPinnedStack(lua_State *apLua_State) {
    StringPinner *pNext = m_pinnedStrings->getNext();
    m_pinnedStrings->~StringPinner();
    apLua_State->m_global->m_memory.release(m_pinnedStrings, 296, Alloc_String_Pinner);
    m_pinnedStrings = pNext;
}

// Recognizes a statement that is only a call of one of the functions whose calls are to be left out.
Preprocessor::MatchStatus Preprocessor::StrippableAssertMatcher::match(Statement *statement, InternString ** stripNames, unsigned __int64 stripNamesSize) {
    ActionBuffer & actions = statement->m_buffer;
    switch (m_state) {
    case STATE_START: {
        if (actions.getSize() < s_matchAssertPrefixLen)
            return MAYBE_MATCH;
        const Action & ident = actions[static_cast<unsigned int>(s_matchAssertIdentPosition)];
        if (ident.m_type != E_onPrefixIdent) {
            m_state = STATE_NO_MATCH;
            return NO_MATCH;
        }
        bool found = false;
        for (unsigned __int64 i = 0; i < stripNamesSize; ++i) {
            if (ident.m_args.ArgString.arg1 == stripNames[i]) {
                found = true;
                break;
            }
        }
        if (!found) {
            m_state = STATE_NO_MATCH;
            return NO_MATCH;
        }
        m_state = STATE_FOUND_IDENT;
    }
    case STATE_FOUND_IDENT:
        for (unsigned __int64 i = 0; i < s_matchAssertPrefixLen; ++i) {
            if (actions[static_cast<unsigned int>(i)].m_type != s_matchAssertPrefix[i]) {
                m_state = STATE_NO_MATCH;
                return NO_MATCH;
            }
        }
        m_state = STATE_MATCHED_PREFIX;
    case STATE_MATCHED_PREFIX: {
        if (actions.getTop().m_type != E_onStatementEnd)
            return MAYBE_MATCH;
        ActionBuffer::iterator it = actions.getStartIterator();
        while (it.getIndex() != s_matchAssertPrefixLen - 1)
            it.next();
        it.next();
        unsigned __int64 depth = 1;
        while (depth) {
            if (!it.getValue())
                return MAYBE_MATCH;
            if (it.getValue()->m_type == E_onFunctionArgumentsStart)
                ++depth;
            else if (it.getValue()->m_type == E_onFunctionArgumentsEnd)
                --depth;
            it.next();
        }
        if (it.getIndex() + s_matchAssertPostfixLen != actions.getSize()) {
            m_state = STATE_NO_MATCH;
            return NO_MATCH;
        }
        for (unsigned __int64 i = 0; i < s_matchAssertPostfixLen; ++i, it.next()) {
            if (it.getValue()->m_type != s_matchAssertPostfix[i]) {
                m_state = STATE_NO_MATCH;
                return NO_MATCH;
            }
        }
        m_state = STATE_MATCH;
        return MATCH;
    }
    case STATE_NO_MATCH:
        return NO_MATCH;
    case STATE_MATCH:
        return MATCH;
    }
    return NO_MATCH;
}

int BytecodeReader::Reader::readByte(unsigned char &value) { return readVars(reinterpret_cast<char *>(&value), sizeof(value), sizeof(value)); }

void Visitor::visit_children(MemoryManager &) {}

int TrivialHash::getToken(const char *string, const unsigned __int64 length) {
    if (length > CompilerLexer::c_maxKeywordLen)
        goto noKeyword;
    {
        const int i = m_hashedTokens[hashString(string, length)];
        if (length != m_tokens[i].m_size)
            goto noKeyword;
        switch (length) {
        case 10:
            if (string[9] != m_tokens[i].m_str[9])
                goto noKeyword;
        case 9:
            if (string[8] != m_tokens[i].m_str[8])
                goto noKeyword;
        case 8:
            if (string[7] != m_tokens[i].m_str[7])
                goto noKeyword;
        case 7:
            if (string[6] != m_tokens[i].m_str[6])
                goto noKeyword;
        case 6:
            if (string[5] != m_tokens[i].m_str[5])
                goto noKeyword;
        case 5:
            if (string[4] != m_tokens[i].m_str[4])
                goto noKeyword;
        case 4:
            if (string[3] != m_tokens[i].m_str[3])
                goto noKeyword;
        case 3:
            if (string[2] != m_tokens[i].m_str[2])
                goto noKeyword;
        case 2:
            if (string[1] != m_tokens[i].m_str[1])
                goto noKeyword;
        case 1:
            if (string[0] != m_tokens[i].m_str[0])
                goto noKeyword;
        }
        return m_tokens[i].m_id;
    }
noKeyword:
    return -1;
}

void GarbageCollector::initWeakStack(int size) {
    while ((m_weakStack.m_storage = static_cast<WeakStack_Entry *>(m_memory->allocateNoHeader(size * sizeof(WeakStack_Entry), Alloc_GC_WeakStack))) == 0)
        OutOfMemoryError(m_mainState, size * sizeof(WeakStack_Entry));
    memset(m_weakStack.m_storage, 0, size * sizeof(WeakStack_Entry));
    m_weakStack.m_numAllocated = size;
    m_weakStack.m_numEntries = 0;
}

void HeapVisualizer::write(const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    hksf_vfprint(m_file, format, arguments);
    va_end(arguments);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_pclose(HksFile *file) {
    return _pclose(reinterpret_cast<FILE *>(file->m_file));
}

int luaL_argerror(lua_State *apLua_State, int aiValue, const char *apString) {
    return hksi_luaL_argerror(apLua_State, aiValue, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int base_error(lua_State *state) {
    int level = luaL_optinteger(state, 2, 1);
    hksi_lua_settop(state, 1);
    if (level > 0 && hksi_lua_isstring(state, 1)) {
        luaL_where(state, level);
        hksi_lua_insert(state, 1);
        S_API_STACK_PUSH(state, hks_obj_newlstringhashed(state, "\n", 1, 0x6b36abba));
        hks_traceback(state, state, level - 1, 10);
        lua_concat(state, 4);
    }
    return lua_error(state);
}

void regexCheckPredefinedSets() {}

void CodeGenerator::onSubexpressionEnd() {}

}}  // namespace hkbInternal::hks

hkbInternal::hks::netTransportTCPIP::netTransportTCPIP(hkbInternal::hks::Debugger *apArg2, int apArg3,
    bool apArg4) : hkbInternal::hks::netTransport(apArg2) {
    m_port = apArg3;
    m_sock = -1;
    m_errorCode = 0;
    m_status = NOT_SETUP;
    if (!apArg4)
        netTransportTCPIP::StartNetworking();
}

namespace hkbInternal { namespace hks {

// A size has as many bytes as on the machine that wrote it.
int BytecodeReader::Reader::readSize(unsigned __int64 &value) {
    if (m_sizeTSize == 4) {
        unsigned int shortValue;
        int success = readVars(reinterpret_cast<char *>(&shortValue), sizeof(shortValue), sizeof(shortValue));
        value = shortValue;
        return success;
    } else {
        unsigned __int64 longValue;
        int success = readVars(reinterpret_cast<char *>(&longValue), m_sizeTSize, m_sizeTSize);
        value = longValue;
        return success;
    }
}

// An arithmetic operation whose operands are not both numbers: strings that look like numbers count as such, and the rest goes to the metamethods.
template <class Op>
HksObject operator_outofline(lua_State *state, HksObject a, HksObject b, const hksInstruction *instruction) {
    float numberA;
    float numberB;
    if (!tonumber(&a, &numberA) && !tonumber(&b, &numberB)) {
        HksObject result;
        result.v.number = Op::go(numberA, numberB);
        result.t = TNUMBER;
        return result;
    }
    hksi_lua_checkstack(state, 3);
    callBinaryHandler(state, &a, &b, Op::metamethod, Op::name, instruction);
    HksObject result = state->m_apistack.top[-1];
    hksi_lua_pop(state, 1);
    return result;
}
template HksObject operator_outofline<OpcodeAdd>(lua_State *, HksObject, HksObject, const hksInstruction *);

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

template <class Key, class Value, int RAW>
void LuaObject::SetByType(const Key key, const Value value) {
    lua_State * state = GetCState();
    lua_checkstack(state, 3);
    LPCD::Push(state, *this);
    LPCD::Push(state, key);
    LPCD::Push(state, value);
    if (RAW)
        lua_rawset(state, -3);
    else
        lua_settable(state, -3);
    lua_pop(state, 1);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

template HksObject operator_outofline<OpcodeDiv>(lua_State *, HksObject, HksObject, const hksInstruction *);
template HksObject operator_outofline<OpcodeMod>(lua_State *, HksObject, HksObject, const hksInstruction *);
template HksObject operator_outofline<OpcodeMul>(lua_State *, HksObject, HksObject, const hksInstruction *);
template HksObject operator_outofline<OpcodePow>(lua_State *, HksObject, HksObject, const hksInstruction *);
template HksObject operator_outofline<OpcodeSub>(lua_State *, HksObject, HksObject, const hksInstruction *);
template HksObject operator_outofline<OpcodeUnm>(lua_State *, HksObject, HksObject, const hksInstruction *);

void Visitor::visit_children(GarbageCollector &collector) {
    visit_item(collector.m_mainState);
    visit_item(collector.m_resumeStack);
    visit_item(collector.m_weakStack);
    visit_item(collector.m_greyStack);
    visit_item(collector.m_safeTableValue);
    visit_item(collector.m_safeValue);
}

int StringTable::naturalPosition(unsigned int auiValue) const {
    return m_data[m_mask & auiValue]->getHash() & m_mask;
}

void BytecodeWriter::dumpConstants(const Method *method) {
    unsigned int size = method->constants.size;
    const HksObject * constant = method->constants.data;
    dumpInt(size);
    for (unsigned int i = 0; i < size; ++i, ++constant) {
        switch (objectType(constant)) {
        case TNIL:
            dumpChar(TNIL);
            break;
        case TBOOLEAN:
            dumpChar(TBOOLEAN);
            dumpChar(static_cast<char>(constant->v.boolean));
            break;
        case TLIGHTUSERDATA:
            dumpChar(TLIGHTUSERDATA);
            dumpSize(reinterpret_cast<unsigned __int64>(constant->v.ptr));
            break;
        case TNUMBER:
            dumpChar(TNUMBER);
            dumpNumber(constant->v.number);
            break;
        case TSTRING:
            dumpChar(TSTRING);
            dumpString(constant->v.str);
            break;
        default:
            dumpChar(TNIL);
            break;
        }
    }
}

void CodeGenerator::onSimpleStatementStart() {
    getExpStack().increment();
}

static unsigned int HASH_INTEGER(unsigned int mask, int value) { return mask & value; }

int os_rename(lua_State *state) {
    const char * from = luaL_checklstring(state, 1, 0);
    const char * to = luaL_checklstring(state, 2, 0);
    if (hksf_rename(from, to)) {
        hksi_lua_settop(state, 0);
        hksi_lua_pushnil(state);
        pushstrerror(state, from);
        return 3;
    }
    hksi_lua_settop(state, 0);
    hksi_lua_pushboolean(state, 1);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_buffinit(lua_State *apLua_State, luaL_Buffer *apLuaL_Buffer) {
    apLuaL_Buffer->L = apLua_State;
    apLuaL_Buffer->lvl = 0;
    apLuaL_Buffer->p = apLuaL_Buffer->buffer;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Parser::parseForList(InternString *iterator, InternString *type) {
    m_acceptor->onForListStart();
    m_acceptor->onForListIteratorsStart();
    if (type)
        m_acceptor->onForListIteratorTyped(iterator, type);
    else
        m_acceptor->onForListIterator(iterator);
    for (CompilerLexer * lexer = m_lexer; lexer->getCurrentToken() == ','; lexer = m_lexer) {
        lexer->readToken();
        if (m_lexer->getCurrentToken() != TK_NAME)
            signalTokenExpectedError(TK_NAME);
        InternString * name = m_lexer->getCurrentToken().getStr();
        if (m_lexer->peekNextToken() == ':') {
            m_lexer->readToken();
            m_lexer->readToken();
            checkCurrentToken(TK_NAME);
            m_acceptor->onForListIteratorTyped(name, m_lexer->getCurrentToken().getStr());
        } else {
            m_acceptor->onForListIterator(name);
        }
        m_lexer->readToken();
    }
    m_acceptor->onForListIteratorsEnd();
    checkExpectedToken(TK_IN);
    m_acceptor->onForListIterSourceStart();
    m_acceptor->onForListIterSourceEnd(parseExpressionList());
    parseForBody();
    m_acceptor->onForListEnd();
}

bool DebugInstance::SteppingTest(lua_State *state, int line) {
    switch (m_owner->m_runMode) {
    case Debugger::RUN_STEP_IN:
        return true;
    case Debugger::RUN_STEP_OUT:
        if (m_owner->m_targetCallstackLevel <= 0 && (!m_owner->m_targetState || m_owner->m_targetState == state))
            return true;
        break;
    case Debugger::RUN_STEP_OVER:
        if (m_owner->m_targetCallstackLevel <= 0 && (!m_owner->m_targetState || m_owner->m_targetState == state) && line != m_debugStepLastLine)
            return true;
        break;
    }
    return false;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_obj_setmetatable(lua_State *apLua_State, const HksObject *apHksObject, const HksObject *apHksObject2) {
    hks::setMetaTable(apLua_State, apHksObject, apHksObject2);
    return 0;
}

int hksf_fgetc(HksFile *file) {
    return fgetc(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int math_randomseed(lua_State *apLua_State) {
    srand(luaL_checkinteger(apLua_State, 1));
    return 0;
}

void Serializer::unpersistFunction() {
    unpersistMethod();
    HksObject closure;
    closure.v.closure = createHksClosure(m_state, m_state->m_apistack.top[-1].v.closure->m_method, m_state->globals.v.table);
    closure.t = TIFUNCTION;
    S_API_STACK_PUSH(m_state, closure);
    hksi_lua_remove(m_state, -2);
    createUnpersistReference();
    unpersistNext();
    if (hksi_lua_isnil(m_state, -1)) {
        hksi_lua_pop(m_state, 1);
        hksi_lua_pushvalue(m_state, LUA_GLOBALSINDEX);
    }
    hksi_lua_setfenv(m_state, -2);
    HksClosure * function = m_state->m_apistack.top[-1].v.closure;
    int count = readInt();
    for (int i = 0; i < count; ++i)
        unpersistUpValue(function, i, 0);
}

void StringTable::grow(lua_State *state) {
    const unsigned int oldSize = getSize();
    InternString ** oldData = m_data;
    const unsigned int newSize = oldSize * 2;
    m_data = static_cast<InternString **>(state->m_global->m_memory.allocateNoHeader(newSize * sizeof(InternString *), Alloc_String_Table));
    memset(m_data, 0, newSize * sizeof(InternString *));
    m_mask = newSize - 1;

    // The collector begins again with the new table: what it has visited already must survive the second visit.
    for (unsigned int i = 0; i < state->m_global->m_collector.m_stringTableIndex; ++i) {
        InternString * string = oldData[i];
        if (string && !string->isStatic())
            string->setBlack();
    }
    state->m_global->m_collector.m_stringTableIndex = 0;

    for (unsigned int i = 0; i < oldSize; ++i) {
        InternString * string = oldData[i];
        if (string)
            insert(string, string->getHash());
    }
    freeMemoryNoHeader(state, oldData, oldSize * sizeof(InternString *), Alloc_String_Table);
}

HashTable *GetCurrentCallingEvironment(hkbInternal::lua_State *state) {
    if (static_cast<int>(state->m_callStack.getLevel()) < 0)
        return reinterpret_cast<HashTable *>(state->globals.v.cClosure);
    hkbInternal::HksObject caller = state->m_apistack.base[-1];
    if ((caller.t & 0xF) == 6)
        return caller.v.cClosure->m_env;
    return caller.v.cClosure->m_env;
}

static unsigned int HASH_NUMBER(unsigned int mask, float value) { return HASH_INTEGER(mask, static_cast<int>(value)); }

void CodeGenerator::onSimpleStatementEnd() {
    getExpStack().decrement();
}

HksObject gettable_event_outofline_other(lua_State *state, HksObject object, const HksObject *key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = getmetatable_register(state, object);
    if (!metatable)
        metamethodIndexError(state, RegType(object));
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        metamethodIndexError(state, RegType(object));
    return gettable_event_outofline_tail(state, object, key, pc, handler, level);
}

int netTransportTCPIP::StartNetworking() {
    if (isNetworkingConfigured() == 0)
        initializeNetworking();
    if (m_status == netTransport::NOT_SETUP) {
        SetupListeningSocket();
        if (m_errorCode == 0)
            m_status = netTransport::NO_CLIENT;
    }
    return 0;
}

static int base_pcall(lua_State *state) {
    int numArgs = hksi_lua_gettop(state) - 1;
    luaL_checkany(state, 1);
    int success = lua_pcall(state, numArgs, -1, 0) == 0;
    hksi_lua_pushboolean(state, success);
    hksi_lua_insert(state, 1);
    return hksi_lua_gettop(state);
}

static int math_sin(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, sinf(x));
    return 1;
}

static unsigned int GENERIC_HASH(unsigned int mask, const void *pointer) {
    unsigned int hash = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pointer) >> 3);
    hash *= 0x9e3779b1;
    return hash & mask;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_buffinit(lua_State *apLua_State, luaL_Buffer *apLuaL_Buffer) {
    hksi_luaL_buffinit(apLua_State, apLuaL_Buffer);
}

int hksf_fseek(HksFile *file, long offset, int whence) {
    return fseek(reinterpret_cast<FILE *>(file->m_file), offset, whence);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Visitor::visit_children(ApiStack &stack) {
    for (HksObject * object = stack.bottom; object != stack.top; ++object)
        visit_item(*object);
}

// The results of a call that is a statement are not used.
void CodeGenerator::onSimpleStatementFuncall() {
    unsigned int & instruction = getTopFunInst(getTopExp().getInfo());
    getTopFunInst(getTopExp().getInfo()) = SET_INSN_ARGC(instruction, 1);
}

void InstructionProfiler::profile(lua_State *state, const HksObject *constants, HksObject *base, unsigned int insn) {
    m_opcodes[static_cast<unsigned char>(insn >> 25) & 0x7f]->profile(state, constants, base, insn);
}

void StructInst::setMetaSlot(lua_State *state, const HksObject *metatable) {
    if (!getProto()->hasMeta())
        hksi_luaL_error(state, "Cannot set meta slot as it is not defined in structure '%s'.", getProto()->getName()->getData());
    const StructSlot * slot = getProto()->getMetaSlot();
    if (!slot->checkAssignmentType(metatable))
        StructUtil::throwTypeError(state, slot, metatable, "Type check failed when setting meta slot on instance of '%s':", getProto()->getName()->getData());

    HksValue value;
    int type = objectType(metatable);
    if (type == TNIL)
        value.ptr = 0;
    else if (type == TSTRUCT)
        value.ptr = reinterpret_cast<void *>(reinterpret_cast<unsigned __int64>(metatable->v.ptr) | 1);
    else
        value.ptr = metatable->v.ptr;
    setValuePosOffset(2, value);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksObject hks_obj_gettable(lua_State *state, HksObject object, const HksObject *key) { return gettable_event(state, object, key, 0, 32); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int BytecodeReader::Reader::readString(InternString *& string) {
    unsigned __int64 size;
    int success = readSize(size);
    unsigned __int64 length = size;
    if (success && length == 0) {
        string = 0;
        return 1;
    }
    if (length > m_stringbuffersize) {
        if (m_stringbuffer)
            freeMemoryNoHeader(m_state, m_stringbuffer, m_stringbuffersize, Alloc_ByteCodeReader_Data);
        m_stringbuffersize = length + 16;
        m_stringbuffer = static_cast<char *>(getMemoryNoHeader(m_state, m_stringbuffersize, Alloc_ByteCodeReader_Data));
    }
    if (success) {
        if (readBytes<1>(m_stringbuffer, length)) {
            success = 1;
            string = m_state->m_global->m_stringTable.internPinned(m_state, m_stringbuffer, length - 1);
        } else {
            success = 0;
        }
    }
    return success;
}

void CallStack::functionTailCall(lua_State *state, HksObject *function, HksObject *end) {
    ActivationRecord * record = m_current;
    HksClosure * closure = function->v.closure;
    HksObject * base = state->m_apistack.base - record->m_numVarargs;
    ++record->m_tailCallDepth;
    record->m_numVarargs = 0;
    HksObject * arguments = base - 1;
    HksObject * top = base - 1;
    while (function != end) {
        *top = *function;
        ++function;
        ++top;
    }
    state->m_apistack.base = base;
    adjustLuaParams(state, closure, arguments, top);
}

int Debugger::OnPoll(DebugInstance *apDebugInstance) {
    return OnPollCallback(apDebugInstance);
}

static int freq_comparison(const void *a, const void *b) {
    const IProfiler * left = *static_cast<IProfiler * const *>(a);
    const IProfiler * right = *static_cast<IProfiler * const *>(b);
    return static_cast<int>(right->opcodeFrequency() - left->opcodeFrequency());
}

static int math_sinh(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, sinhf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_pushresult(luaL_Buffer *buffer) {
    hksi_bufferToStack(buffer);
    hksi_lua_concat(buffer->L, buffer->lvl);
}

int hksf_ftell(HksFile *file) {
    return ftell(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onAssignmentStart(const unsigned int numVariables) {
    if (numVariables == 1) {
        checkCondition(getTopExp().m_kind >= VLOCAL && getTopExp().m_kind <= VINDEXED, "syntax error (non-variable on the right hand side of an assignment)");
        getTopFun().m_assignLHS.push(getTopExp());
        getExpStack().increment();
    } else {
        checkCondition(getTopFun().m_assignLHS.getTop().m_kind >= VLOCAL && getTopFun().m_assignLHS.getTop().m_kind <= VINDEXED,
                       "syntax error (non-variable on the right hand side of an assignment)");
    }
}

static void settimetable(lua_State *state, const char *key, int value) {
    hksi_lua_pushinteger(state, value);
    hksi_lua_setfield(state, -2, key);
}

static int base_xpcall(lua_State *state) {
    luaL_checkany(state, 2);
    hksi_lua_settop(state, 2);
    hksi_lua_insert(state, 1);
    int success = lua_pcall(state, 0, -1, 1) == 0;
    hksi_lua_pushboolean(state, success);
    hksi_lua_replace(state, 1);
    return hksi_lua_gettop(state);
}

void Visitor::visit_children(HksObject &object) {
    switch (objectType(&object)) {
    case TSTRING:
        visit_item(object.v.str);
        break;
    case TTABLE:
        visit_item(object.v.table);
        break;
    case TSTRUCT:
        visit_item(object.v.tstruct);
        break;
    case TUSERDATA:
        visit_item(object.v.userData);
        break;
    case TTHREAD:
        visit_item(object.v.thread);
        break;
    case TIFUNCTION:
        visit_item(object.v.closure);
        break;
    case TCFUNCTION:
        visit_item(object.v.cClosure);
        break;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaopen_profile(lua_State *state) {
static const luaL_Reg profileFunctions[] = {
    {"tick", profile_tick},
    {"stats", profile_stats},
    {"memorystats", profile_memorystats},
    {"graphheap", profile_graphheap},
    {"createuserevent", profile_dummy},
    {"lookupusereventid", profile_dummy},
    {"fireuserevent", profile_dummy},
    {"beginuserevent", profile_dummy},
    {"enduserevent", profile_dummy},
    {0, 0},
};
    hksL_register(state, "profile", profileFunctions, 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static unsigned int STRING_HASH(unsigned int mask, const InternString *string) {
    unsigned __int64 hash = reinterpret_cast<unsigned __int64>(string);
    hash ^= ((hash >> 3) ^ hash) >> 5;
    return static_cast<unsigned int>(hash & mask);
}

static int math_sqrt(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, sqrtf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::GetByName(const char *name) { return GetByType<const char *, 0>(name); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hksf_ungetc(int c, HksFile *file) {
    return ungetc(c, reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int os_date(lua_State *state) {
    const char * format = luaL_optlstring(state, 1, "", 0);
    time_t t = luaL_optinteger(state, 2, -1);
    if (t == -1)
        t = time(0);

    struct tm date;
    if (*format == '!') {
        ++format;
        gmtime_s(&date, &t);
    } else {
        localtime_s(&date, &t);
    }

    if (format[0] == 0) {
        format = "%c";
    } else if (format[0] == '*' && format[1] == 't' && format[2] == 0) {
        lua_createtable(state, 10, 1);
        settimetable(state, "year", date.tm_year + 1900);
        settimetable(state, "month", date.tm_mon + 1);
        settimetable(state, "day", date.tm_mday);
        settimetable(state, "hour", date.tm_hour);
        settimetable(state, "min", date.tm_min);
        settimetable(state, "sec", date.tm_sec);
        settimetable(state, "wday", date.tm_wday + 1);
        settimetable(state, "yday", date.tm_yday + 1);
        if (date.tm_isdst >= 0) {
            hksi_lua_pushboolean(state, date.tm_isdst > 0);
            hksi_lua_setfield(state, -2, "isdst");
        }
        return 1;
    }

    char buffer[1024];
    if (strftime(buffer, sizeof(buffer), format, &date))
        hksi_lua_pushstring(state, buffer);
    else
        hksi_lua_pushnil(state);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_pushresult(luaL_Buffer *apLuaL_Buffer) {
    hksi_luaL_pushresult(apLuaL_Buffer);
}

void hksi_hks_setname(lua_State *state, const char *name) {
    state->m_name = state->m_global->m_stringTable.intern(state, name, strlen(name));
    HksObject object;
    object.t = TSTRING;
    object.v.str = state->m_name;
    GC_WRITE_BARRIER(state->m_global->m_collector, state, &object);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int debug_getmetatable(lua_State *state) {
    luaL_checkany(state, 1);
    if (!hksi_lua_getmetatable(state, 1))
        hksi_lua_pushnil(state);
    return 1;
}

// The listening socket is given up as soon as there is a client.
int netTransportTCPIP::CheckForNewClient() {
    if (m_status != NO_CLIENT && m_status != NEW_CLIENT)
        return 0;
    unsigned __int64 client = accept(m_sock, 0, 0);
    if (isInvalidSocket(client)) {
        if (getNetworkErrorCode() != WSAEWOULDBLOCK) {
            if (isInvalidSocket(m_sock)) {
                Shutdown();
                return -1;
            }
            m_status = NO_CLIENT;
        }
        return 0;
    }
    resetSocket();
    m_sock = client;
    setBlocking();
    setBuffLenImpl(m_sock, 0x78000);
    setNoLingerImpl(m_sock);
    m_status = HAVE_CLIENT;
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::GetByIndex(const int index) { return GetByType<const int, 0>(index); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

unsigned int HASH_HKS_OBJECT(unsigned int mask, const HksObject *object) {
    switch (objectType(object)) {
    case TNUMBER:
        return HASH_NUMBER(mask, object->v.number);
    case TSTRING:
        return STRING_HASH(mask, object->v.str);
    default:
        return GENERIC_HASH(mask, object->v.ptr);
    }
}

void InstructionProfiler::dump(lua_State *state, void (*log)(lua_State *, const char *, ...)) {
    log(state, "Instruction profile:\n");
    IProfiler * sorted[HKS_OPCODE_MAX];
    for (int i = 0; i < HKS_OPCODE_MAX; ++i)
        sorted[i] = m_opcodes[i];
    qsort(sorted, HKS_OPCODE_MAX, sizeof(IProfiler *), freq_comparison);
    for (int i = 0; i < HKS_OPCODE_MAX; ++i)
        sorted[i]->dump(state, log);
}

// The iterator is a light user data: the index of a slot, or of an entry of the backing table.
void StructInst::struct_next_implementation(HksObject &iterator, HksObject &key, HksObject &value) const {
    const StructProto * proto = getProto();
    unsigned __int64 index;
    if (objectType(&iterator) == TNIL) {
        index = 0x40000000;
    } else {
        index = reinterpret_cast<unsigned __int64>(iterator.v.ptr);
        if (index - 0x40000000 > 0x3fffffff)
            goto backTable;
    }
    {
        const unsigned __int64 size = proto->getSlotsSize();
        index = (index & 0xbfffffff) + 1;
        for (; index < size; ++index) {
            const StructSlot * slot = proto->getSlot(static_cast<unsigned int>(index));
            if (!slot->isSpecial() && getValueType(slot) != TNIL) {
                iterator.t = TLIGHTUSERDATA;
                iterator.v.ptr = reinterpret_cast<void *>(index | 0x40000000);
                key.v.str = slot->getName();
                key.t = TSTRING;
                value = getAsRegister(slot);
                return;
            }
        }
    }
    iterator.v.ptr = 0;
    iterator.t = TLIGHTUSERDATA;
backTable:
    if (getBackTable())
        getBackTable()->hksNext(iterator, key, value);
    else
        iterator.t = TNIL;
}

void GarbageCollector::initialize(lua_State *state, int pause, int stepMultiplier, int (*policy)(lua_State *), int weakStackSize) {
    memset(this, 0, sizeof(GarbageCollector));
    m_costs.initialize();
    m_unit = m_costs.calculateScale();
    m_target = stepMultiplier > 0 ? 1 : INT_MIN;
    m_mainState = state;
    m_memory = &state->m_global->m_memory;
    m_stopped = true;
    m_stepsLeft = m_unit * stepMultiplier;
    m_stepLimit = m_unit * stepMultiplier;
    m_gcPolicy = policy;
    m_phase = GCFINISHED;
    m_pauseMultiplier = pause;
    m_stepMultiplier = stepMultiplier;
    m_stepTriggerCountdown = 317;
    m_lastBlackUD = static_cast<UserData *>(state->m_global->m_userDataList.getStartPrev());
    initVisitStack();
    initWeakStack(weakStackSize);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

char * hksf_fgets(char *buffer, int size, HksFile *file) {
    return fgets(buffer, size, reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int base_dofile(lua_State *state) {
    const char * fileName = 0;
    if (hksi_lua_gettop(state) > 0) {
        fileName = luaL_checklstring(state, 1, 0);
        hksi_lua_settop(state, 0);
    }
    if (luaL_loadfile(state, fileName))
        lua_error(state);
    lua_call(state, 0, -1);
    return hksi_lua_gettop(state);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::GetByObject(const LuaObject &object) { return GetByType<const LuaObject &, 0>(object); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hks_obj_settable(lua_State *state, const HksObject *object, const HksObject *key, const HksObject *value) { settable_event(state, *object, key, value, 0, 32); }

int luaL_callmeta(lua_State *state, int index, const char *event) {
    if (index <= 0)
        index += hksi_lua_gettop(state) + 1;
    if (luaL_getmetafield(state, index, event)) {
        hksi_lua_pushvalue(state, index);
        lua_call(state, 1, 1);
        return 1;
    }
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::RawGetByName(const char *name) { return GetByType<const char *, 1>(name); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int math_tan(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, tanf(x));
    return 1;
}

static int debug_getregistry(lua_State *state) {
    hksi_lua_pushvalue(state, LUA_REGISTRYINDEX);
    return 1;
}

void CompilerToken::toString(char *out, const unsigned __int64 size) const {
    if (m_id < CompilerTokens::TK_AND) {
        unsigned char character = static_cast<unsigned char>(m_id);
        if (iscntrl(character))
            hkss_stringPrint(out, size, "char(%u)", m_id);
        else
            hkss_stringPrint(out, size, "%c", static_cast<char>(character));
    } else {
        hkss_stringCopy(out, size, CompilerLexer::c_tokenNames[m_id - CompilerTokens::TK_AND]);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_readFloat(HksFile *file, float *value) {
    return fscanf_s(reinterpret_cast<FILE *>(file->m_file), "%f", value);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void DebugInstance::LuaFunctionCall(lua_State *apLua_State) {
    if (m_DebuggerLevel == 0)
        SteppingCallHandler(apLua_State);
}

// The values are in registers in the order of the variables, so the last variable comes first.
void CodeGenerator::onAssignmentEnd(const unsigned int numVariables) {
    if (!m_assignmentSkipStore) {
        ExpDescription value(VNONRELOC, getTopFun().m_firstFreeReg - 1);
        HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2> & typing = getTopFun().m_expListStack.getTop().m_listTyping;
        value.m_inferredType = typing.getTop().m_type;
        value.m_inferredProto = typing.getTop().m_proto;
        storeVariable(getTopFun().m_assignLHS.getTop(), value);
        typing.decrement();
    }
    m_assignmentSkipStore = 0;
    getTopFun().m_assignLHS.decrement();
    if (numVariables == 1)
        getTopFun().m_expListStack.destructDecrement();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::RawGetByIndex(const int index) { return GetByType<const int, 1>(index); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hks_obj_rawget(lua_State *, const HksObject *object, const HksObject *key, HksObject *result) {
    if (objectType(object) == TTABLE) {
        HksObject found = object->v.table->getValue(key);
        *result = found;
    } else {
        HksObject found = object->v.tstruct->getValue(key);
        *result = found;
    }
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

bool CallStack::containsAnyLua(lua_State *state) const {
    for (int level = getLevel(); level >= 0; --level) {
        if (isLua(state, level))
            return true;
    }
    return false;
}

static int debug_getupvalue(lua_State *state) {
    luaL_checktype(state, 1, LUA_TFUNCTION);
    int index = luaL_checkinteger(state, 2);
    if (!hksi_lua_iscfunction(state, 1)) {
        const char * name = lua_getupvalue(state, 1, index);
        if (name) {
            hksi_lua_pushlstring(state, name, strlen(name));
            hksi_lua_insert(state, -2);
            return 2;
        }
    }
    return 0;
}

static int math_tanh(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, tanhf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_setname(lua_State *apLua_State, const char *apString) {
    hksi_hks_setname(apLua_State, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::RawGetByObject(const LuaObject &object) { return GetByType<const LuaObject &, 1>(object); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hksf_ferror(HksFile *file) {
    return ferror(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void BytecodeWriter::dumpChildren(const Method *apMethod, const InternString *apInternString) {
    dumpInt(apMethod->children.size);
    for (unsigned int i = 0; i < apMethod->children.size; ++i)
        dumpMethod(apMethod->children.data[i], apInternString);
}

// Strings behind the gap move into it if they could not be found otherwise. Returns where the collector goes on:
// strings that come to lie before that place are not visited again, so they stay black.
unsigned int StringTable::removeItem(lua_State *state, const unsigned int index) {
    --m_count;
    freeMemoryNoHeader(state, m_data[index], m_data[index]->getAllocatedSize(), Alloc_String);
    m_data[index] = 0;
    if (isEmptySlot(index + 1))
        return index;

    unsigned int gap = index;
    unsigned int end = index + 2;
    while (!isEmptySlot(end))
        ++end;

    unsigned int next = index;
    for (unsigned int i = end - 1; i > gap; --i) {
        const unsigned int natural = naturalPosition(i);
        const bool wrapped = end >= getSize() || natural > i;
        const unsigned int wrappedEnd = end & m_mask;
        const bool before = !wrapped && natural <= gap;
        const bool beforeWrapped = wrapped && natural <= gap && natural > wrappedEnd;
        const bool behindWrapped = wrapped && natural >= index && gap < wrappedEnd;
        if (before || beforeWrapped || behindWrapped) {
            const unsigned int to = gap & m_mask;
            const unsigned int from = i & m_mask;
            m_data[to] = m_data[from];
            m_data[from] = 0;
            gap = i;
            i = end;
            if (to < next) {
                if (from >= next) {
                    for (unsigned int k = to + 1; k < next; ++k) {
                        if (m_data[k] && !m_data[k]->isStatic())
                            m_data[k]->setBlack();
                    }
                    next = to;
                }
            } else if (from < next) {
                if (!m_data[to]->isStatic())
                    m_data[to]->setBlack();
            }
        }
    }
    return next;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::operator[](const char *name) const { return GetByType<const char *, 1>(name); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Serializer::unpersistUserdata() {
    unsigned __int64 size = readKsSize();
    void * data = hksi_lua_newuserdata(m_state, size);
    createUnpersistReference();
    read(data, size);
    unpersistNext();
    hksi_lua_setmetatable(m_state, -2);
}

void Visitor::visit_children(StringTable &table) {
    for (unsigned int i = 0; i < table.getSize(); ++i) {
        if (table.get(i))
            visit_item(table.get(i));
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_checkany(lua_State *apLua_State, int aiValue) {
    if (hksi_lua_type(apLua_State, aiValue) == -1)
        luaL_argerror(apLua_State, aiValue, "value expected");
}

const char * hksi_hks_getname(lua_State *state) { return state->m_name->getData(); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int base_loadfile(lua_State *state) {
    const char * fileName = luaL_optlstring(state, 1, 0, 0);
    if (!fileName)
        return luaL_error(state, "Filename not provided to loadfile(). The Havok Script VM does not support getting the name from STDIN.");
    if (luaL_loadfile(state, fileName)) {
        hksi_lua_pushnil(state);
        hksi_lua_insert(state, -2);
        return 2;
    }
    return 1;
}

HksObject gettable_event_string_outofline_table(lua_State *state, HksObject object, HksObject key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = RegTable(object)->m_meta;
    if (!metatable)
        return NilValue;
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        return NilValue;
    return gettable_event_string_outofline_tail(state, object, key, pc, handler, level);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::operator[](const int index) const { return GetByType<const int, 1>(index); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hksf_setVbuf(HksFile *file, char *buffer, int mode, unsigned __int64 size) {
    return setvbuf(reinterpret_cast<FILE *>(file->m_file), buffer, mode, size);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// The first level keeps only the names of the functions and where they begin and end.
void BytecodeWriter::dumpDebug(const Method *method, const InternString *parentSource) {
    if (!method->m_debug || m_stripLevel == 2) {
        dumpInt(0);
        return;
    }
    if (m_stripLevel == 1) {
        dumpInt(1);
        dumpInt(0);
        dumpInt(0);
        dumpInt(0);
        dumpInt(method->m_debug->line_defined);
        dumpInt(method->m_debug->last_line_defined);
        dumpString(parentSource ? 0 : method->m_debug->source);
        dumpString(method->m_debug->name);
    } else {
        dumpInt(1);
        unsigned int numLines = method->m_debug->lineInfo.size;
        dumpInt(numLines);
        unsigned int numLocals = method->m_debug->localInfo.size;
        dumpInt(numLocals);
        unsigned int numUpvalues = method->m_debug->upvalInfo.size;
        dumpInt(numUpvalues);
        dumpInt(method->m_debug->line_defined);
        dumpInt(method->m_debug->last_line_defined);
        dumpString(parentSource ? 0 : method->m_debug->source);
        dumpString(method->m_debug->name);
        for (unsigned int i = 0; i < numLines; ++i)
            dumpInt(method->m_debug->lineInfo.data[i]);
        for (unsigned int i = 0; i < numLocals; ++i) {
            dumpString(method->m_debug->localInfo.data[i].name);
            dumpInt(method->m_debug->localInfo.data[i].start_pc);
            dumpInt(method->m_debug->localInfo.data[i].end_pc);
        }
        for (unsigned int i = 0; i < numUpvalues; ++i)
            dumpString(method->m_debug->upvalInfo.data[i]);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

// Writes an object as Lua source. The indent level is -1 when everything has to stand on one line.
bool LuaState::DumpObject(LuaStateOutFile &file, LuaObject &key, LuaObject &value, unsigned int flags, int indentLevel, unsigned int maxIndentLevel) {
    bool alreadyIndented = (flags & 0xf0000000) != 0;
    flags &= 0x0fffffff;
    int type = objectType(&value.m_object);
    if (type != LUA_TNIL) {
        if ((!alreadyIndented && (type == LUA_TLIGHTUSERDATA || type == LUA_TUSERDATA)) || type == TIFUNCTION || type == TCFUNCTION) {
            if (flags & DUMP_WRITEALL) {
                if (!key.IsNil()) {
                    if (type == LUA_TUSERDATA || type == LUA_TLIGHTUSERDATA) {
                        file.Print("-- ");
                        WriteKey(file, key);
                        file.Print(" = '!!!USERDATA!!!'\r\n");
                    } else if (type >= TIFUNCTION && type <= TCFUNCTION) {
                        lua_Debug record;
                        value.Push();
                        lua_getinfo(GetCState(), ">S", &record);
                        file.Print("-- ");
                        WriteKey(file, key);
                        file.Print(" = '!!!FUNCTION!!! %s %d'\r\n", record.source, record.linedefined);
                    } else {
                        file.Print("-- ");
                        WriteKey(file, key);
                        file.Print(" = '!!!HKS_CFUNCTION!!!'\r\n");
                    }
                    return true;
                }
            }
            return false;
        }

        const unsigned int indent = indentLevel == -1 ? 0 : indentLevel;
        if (!alreadyIndented) {
            if (static_cast<unsigned int>(indentLevel) < maxIndentLevel)
                file.Indent(indent);
            else
                file.Print(" ");
            if (!key.IsNil()) {
                WriteKey(file, key);
                file.Print(" = ");
            }
        }

        type = objectType(&value.m_object);
        if (type == LUA_TBOOLEAN) {
            file.Print("%s", value.GetBoolean() ? "true" : "false");
        } else if (type == LUA_TNUMBER) {
            file.Print("%0.8g", value.GetNumber());
        } else if (type == LUA_TSTRING) {
            unsigned __int64 length = value.StrLen();
            luaI_addquotedbinary(file, value.GetString(), length);
        } else if (type == LUA_TTABLE || type == LUA_TSTRUCT) {
            if (indentLevel != -1) {
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel) {
                    file.Print("\r\n");
                    file.Indent(indent);
                }
                if (flags & DUMP_WRITETABLEPOINTERS)
                    file.Print("{ --%8x\r\n", value.GetLuaPointer());
                else
                    file.Print("{");
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel)
                    file.Print("\r\n");
            }

            // First the values with the keys 1, 2, 3, ..., without their keys.
            int index = 1;
            bool wroteComma = false;
            bool isArray = false;
            {
                LuaObject first = value[1];
                LuaObject second = value[2];
                if (!first.IsNil() && !second.IsNil()) {
                    bool isFirst = true;
                    for (;; ++index) {
                        LuaObject element = value[index];
                        if (element.IsNil())
                            break;
                        if (!isFirst && indentLevel != -1) {
                            file.Print(",");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel)
                                file.Print("\r\n");
                        }
                        LuaObject noKey(this);
                        DumpObject(file, noKey, element, flags, indentLevel + 1, maxIndentLevel);
                        isFirst = false;
                    }
                }
            }
            if (index > 1)
                isArray = true;

            if (flags & DUMP_ALPHABETICAL) {
                SimpleList<KeyValue> sorted;
                for (LuaTableIterator it(value); it; it.Next()) {
                    if (it.GetKey().IsNumber() && isArray) {
                        float number = it.GetKey().GetNumber();
                        int integer = static_cast<int>(number);
                        if (number == static_cast<float>(integer) && integer >= 1 && integer < index)
                            continue;
                    }
                    KeyValue entry;
                    entry.key = it.GetKey();
                    entry.value = it.GetValue();
                    sorted.AddTail(entry);
                }
                sorted.Sort();
                if (sorted.GetHeadPosition()) {
                    if (isArray && indentLevel != -1) {
                        file.Print(", ");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel)
                            file.Print("\r\n");
                        wroteComma = true;
                    }
                }
                void * position = sorted.GetHeadPosition();
                while (position) {
                    KeyValue & entry = sorted.GetNext(position);
                    bool written = DumpObject(file, entry.key, entry.value, flags, indentLevel + 1, maxIndentLevel);
                    if (indentLevel != -1 && written) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel)
                            file.Print("\r\n");
                    }
                }
            } else {
                for (LuaTableIterator it(value); it; it.Next()) {
                    if (it.GetKey().IsNumber() && isArray) {
                        float number = it.GetKey().GetNumber();
                        int integer = static_cast<int>(number);
                        if (number == static_cast<float>(integer) && integer >= 1 && integer < index)
                            continue;
                    }
                    if (isArray && !value.IsNil() && !wroteComma) {
                        if (indentLevel != -1) {
                            file.Print(", ");
                            if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel)
                                file.Print("\r\n");
                        }
                        wroteComma = true;
                    }
                    bool written = DumpObject(file, it.GetKey(), it.GetValue(), flags, indentLevel + 1, maxIndentLevel);
                    if (written && indentLevel != -1) {
                        file.Print(",");
                        if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel)
                            file.Print("\r\n");
                    }
                }
            }
            if (isArray && !wroteComma && indentLevel != -1) {
                file.Print(",");
                if (static_cast<unsigned int>(indentLevel + 1) < maxIndentLevel)
                    file.Print("\r\n");
            }

            file.Indent(indent);
            if (indentLevel == 0) {
                file.Print("}");
                if (maxIndentLevel > 1)
                    file.Print("\r\n\r\n");
            } else if (indentLevel > 0) {
                file.Print("}");
            }
        }
        if (indentLevel == 0 && maxIndentLevel != 0)
            file.Print("\r\n");
        return true;
    }
    return false;
}

LuaObject LuaObject::operator[](const LuaObject &object) const { return GetByType<const LuaObject &, 1>(object); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void GarbageCollector::checkStep(lua_State *apLua_State, unsigned __int64 aiValue) {
    m_stepTriggerCountdown -= aiValue;
    if (m_memory->getOccupiedMemory() > m_pauseTriggerMemoryUsage && m_stepTriggerCountdown <= 0 && !m_stopped) {
        m_stepTriggerCountdown = 317;
        if (!m_gcPolicy || m_gcPolicy(m_mainState) == 0) {
            m_stepsLeft = m_stepMultiplier * m_unit * 317;
            increment(apLua_State, GC_CALL_AUTOMATED, 0);
        }
    }
}

void Parser::parseFor(const unsigned int line) {
    const unsigned int firstLine = m_lexer->getLineNumber();
    m_acceptor->onForStart();
    m_lexer->readToken();
    checkCurrentToken(TK_NAME);
    InternString * iterator = m_lexer->getCurrentToken().getStr();
    m_lexer->readToken();
    InternString * type = 0;
    if (testNext(m_lexer, ':')) {
        checkCurrentToken(TK_NAME);
        type = m_lexer->getCurrentToken().getStr();
        m_lexer->readToken();
    }
    switch (m_lexer->getCurrentToken().getId()) {
    case '=':
        parseForNumeric(iterator, type, firstLine);
        break;
    case ',':
    case TK_IN:
        parseForList(iterator, type);
        break;
    default:
        signalError("\"=\" or \",\" expected");
        break;
    }
    checkExectedClosing(TK_FOR, TK_END, line);
    m_acceptor->onForEnd();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *hks_getname(lua_State *apLua_State) {
    return hksi_hks_getname(apLua_State);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static rg_state * rg_new_state(lua_State *state, char ** memory, state_type op, int value, const char *end) {
    rg_state * newState = static_cast<rg_state *>(GET_MEMORY(state, memory, sizeof(rg_state)));
    newState->op = op;
    newState->r = 0;
    newState->out0 = 0;
    newState->out1 = 0;
    newState->value = value;
    return newState;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksFile * hksf_freopen(const char *fileName, const char *mode, HksFile *file) {
    freopen_s(reinterpret_cast<FILE **>(&file->m_file), fileName, mode, reinterpret_cast<FILE *>(file->m_file));
    return file;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int MemoryManager::sweep(int stepsLeft, int freeChunkCost, int traverseCost, int target) {
    ChunkHeader * chunk = m_lastKeptChunk->getNext();
    while (chunk) {
        ChunkHeader * next = chunk->getNext();
        if (chunk->isWhite()) {
            m_lastKeptChunk->setNext(next);
            stepsLeft -= freeChunkCost;
            SweepChunk(chunk);
        } else {
            stepsLeft -= traverseCost;
            m_lastKeptChunk = chunk;
            chunk->setWhite();
        }
        chunk = next;
        if (stepsLeft < target)
            return stepsLeft;
    }
    // What was allocated during the sweep follows the chunks that were kept.
    m_sweepList.append(m_lastKeptChunk, m_allocationList);
    m_allocationList.setList(m_sweepList);
    m_lastKeptChunk = 0;
    return stepsLeft;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_checkinteger(lua_State *state, int narg) {
    int value = hksi_lua_tointeger(state, narg);
    if (value == 0 && !hksi_lua_isnumber(state, narg))
        luaL_typerror(state, narg, "integer");
    return value;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onAssignmentNextStart() {
    getExpStack().increment();
}

int Compiler(lua_State *state, const HksCompilerSettings &options, const char * (*reader)(lua_State *, void *, unsigned __int64 *), void *readerData, const char *chunkName) {
    CompilerFuncArg argument;
    argument.m_options = &options;
    argument.m_reader = reader;
    argument.m_readerData = readerData;
    argument.m_chunkName = chunkName;
    if (!state->m_global->m_stringTable.pushPinnedStack(state)) {
        S_API_STACK_PUSH(state, state->m_global->m_staticStringCache.getStringObject(STATIC_STRING_OUT_OF_MEMORY));
        return LUA_ERRMEM;
    }
    int error = runProtectedAndFixStack(state, CompilerFunc, &argument, 1);
    state->m_global->m_stringTable.popPinnedStack(state);
    return error;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::Insert(const LuaObject &object) {
    LuaObject table = m_state->GetGlobals()["table"];
    LuaObject insert = table["insert"];
    LuaFunction<void> function(insert);
    function(*this, object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(HksClosure::MethodCache &arMethodCache) {}

BytecodeReader::BytecodeReader(lua_State *state, const char * (*reader)(lua_State *, void *, unsigned __int64 *), void *readerData, const char *buffer, unsigned __int64 size, const HksCompilerSettings *settings)
    : m_state(state), m_reader(state, reader, readerData, buffer, size), m_ccallDepth(0), m_method(0), m_compilerSettings(settings), m_formatVersion(0), m_prototypesDataPlace(0) {
    m_next = static_cast<BytecodeReader *>(state->m_global->m_collector.m_bytecodeReader);
    state->m_global->m_collector.m_bytecodeReader = this;
    m_reader.m_owner = this;
}

void HashTable::insertInteger(lua_State *state, const int key, const HksObject *value) {
    unsigned int index = key - 1;
    if (index < m_arraySize) {
        m_arrayPart[index] = *value;
    } else {
        HksObject object;
        object.t = TNUMBER;
        object.v.number = static_cast<float>(key);
        insert(state, &object, value);
    }
    GC_WRITE_BARRIER(state->m_global->m_collector, this, value);
}

// An upvalue is no value of the script, so the references know it by its address.
void Serializer::persistUpValue(UpValue *upvalue) {
    hksi_lua_pushlightuserdata(m_state, upvalue);
    unsigned __int64 reference = getReference();
    if (reference) {
        persistReference(reference);
        hksi_lua_pop(m_state, 1);
        return;
    }
    createPersistReference();
    int tag = SERIALIZER_UPVALUE;
    write(&tag, sizeof(tag));
    S_API_STACK_PUSH(m_state, *upvalue->loc);
    persistTop();
    hksi_lua_pop(m_state, 2);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int hks_identity_map(const char *, int line) { return line; }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onAssignmentNextEnd() {
    ExpDescription & variable = getTopExp();
    if (variable.m_kind == VLOCAL)
        fixAssignmentConflicts();
    getTopFun().m_assignLHS.push(variable);
    getExpStack().decrement();
}

void DebugInstance::MethodCreated(lua_State *state, Method *method) {
    ++m_DebuggerLevel;
    m_owner->OnMethodCreated(this, state, method);
    --m_DebuggerLevel;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksFile * hksf_tmpfile(lua_Alloc allocator, void *userData) {
    HksFile * file = allocateFile(allocator, userData);
    char * name = _tempnam(0, 0);
    fopen_s(reinterpret_cast<FILE **>(&file->m_file), name, "wbD+");
    return file;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int table_sort(lua_State *state) {
    hksL_checktable(state, 1);
    unsigned __int64 size = hksi_lua_objlen(state, 1);
    if (size <= 1)
        return 0;
    hksi_lua_settop(state, 2);
    if (!hksi_lua_isnil(state, 2))
        luaL_argcheck(state, hksi_lua_type(state, 2) == LUA_TFUNCTION, 2, "function expected");
    quicksort(state, 1, static_cast<int>(size), hksi_lua_isnil(state, 2));
    return 0;
}

void Visitor::visit_children(Method::Array<const hksInstruction> &arArray) {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::Insert(const int index, const LuaObject &object) {
    LuaObject table = m_state->GetGlobals()["table"];
    LuaObject insert = table["insert"];
    LuaFunction<void> function(insert);
    function(*this, index, object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

const char * hksi_luaL_checklstring(lua_State *state, int narg, unsigned __int64 *length) {
    const char * string = hksi_lua_tolstring(state, narg, length);
    if (!string)
        hksi_luaL_typerror(state, narg, "string");
    return string;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int debug_setlocal(lua_State *state) {
    lua_Debug record;
    int arg;
    lua_State * thread = getThread(state, arg);
    int level = luaL_checkinteger(state, arg + 1);
    int index = luaL_checkinteger(state, arg + 2);
    luaL_checkany(state, arg + 3);
    if (level < 0)
        return 0;
    if (!lua_getstack(thread, level, &record))
        luaL_argerror(state, arg + 1, "(level out of range)");
    hksi_lua_xmove(state, thread, 1);
    const char * name = lua_setlocal(thread, &record, index);
    if (!name) {
        hksi_lua_pop(thread, 1);
        return 0;
    }
    hksi_lua_pushlstring(state, name, strlen(name));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksCompilerSettings::HksCompilerSettings()
    : m_emitStructCode(1), m_stripNames(0), m_emitGlobalMemoization(1), _m_isHksGlobalMemoTestingMode(0), m_bytecodeSharingFormat(BYTECODE_DEFAULT),
      m_enableIntLiterals(INT_LITERALS_NONE), m_debugMap(hks_identity_map) {}

void hks_obj_rawgeti(lua_State *, const HksObject *object, int index, HksObject *result) {
    if (objectType(object) == TTABLE) {
        HksObject found = object->v.table->getArrayValue(index);
        *result = found;
    } else {
        HksObject found = object->v.tstruct->getArrayValue(index);
        *result = found;
    }
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Debugger::UnRegister(DebugInstance *instance) {
    OnUnRegisterCallBack(instance);
    DebugInstance ** link = &m_head;
    for (DebugInstance * current = *link; current; current = *link) {
        if (current == instance) {
            *link = current->m_next;
            instance->m_mainState->m_global->m_debugger = 0;
            current->~DebugInstance();
            Allocate(current, sizeof(DebugInstance), 0);
            return;
        }
        link = &current->m_next;
    }
}

void Visitor::visit_children(Method::Array<HksObject> &arArray) {}

// What stands behind a percent sign: a set of characters, or the character itself.
static int parse_predefined_character_set(char character) {
    static const char names[] = {'a', 'A', 'c', 'C', 'd', 'D', 'l', 'L', 'p', 'P', 's', 'S', 'u', 'U', 'w', 'W', 'x', 'X', 'z', 'Z'};
    static const short sets[] = {LETTERS, NLETTERS, CONTROL, NCONTROL, DIGITS, NDIGITS, LOWERCASE_LETTERS, NLOWERCASE_LETTERS, PUNCTUATION, NPUNCTUATION, SPACE, NSPACE, UPPERCASE_LETTERS, NUPPERCASE_LETTERS, ALPHANUMERIC, NALPHANUMERIC, HEXADECIMAL, NHEXADECIMAL, ZERO, K_NZERO};
    for (int i = 0; i < 20; ++i) {
        if (character == names[i])
            return sets[i];
    }
    return character;
}

CompilerLexer::CompilerLexer(lua_State *state, CompilerReader reader, const char *sourceName, CompilerStateInterface *compilerState)
    : m_state(state), m_currentBuffer(state, 1024), m_reader(reader), m_lineNumber(1), m_lastLineNumber(1), m_sourceName(sourceName), m_compilerState(compilerState), m_localeDecPoint('.'), m_textMode(ASCII) {
    compilerState->setLexer(this);
}

HksObject gettable_event_string_outofline_struct(lua_State *state, HksObject object, HksObject key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = RegStruct(object)->getMetatable();
    if (!metatable)
        return NilValue;
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        return NilValue;
    return gettable_event_string_outofline_tail(state, object, key, pc, handler, level);
}

void DebugInstance::MethodReleased(lua_State *state, Method *method) {
    ++m_DebuggerLevel;
    m_owner->OnMethodReleased(this, state, method);
    --m_DebuggerLevel;
}

BytecodeReader::~BytecodeReader() { m_state->m_global->m_collector.m_bytecodeReader = m_next; }

void CodeGenerator::onAssignmentBodyStart() { new (&getTopFun().m_expListStack.increment()) FunctionGenerationState::ExpListEntry(m_state); }

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::Remove(const int index) {
    LuaObject table = m_state->GetGlobals()["table"];
    LuaObject remove = table["remove"];
    LuaFunction<void> function(remove);
    function(*this, index);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hksf_debugvprintf(const char *format, char *args) {
    char message[1000];
    _vsnprintf_s(message, sizeof(message), _TRUNCATE, format, args);
    OutputDebugStringA(message);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CompilerLexer::signalError(const char *apString) {
    m_compilerState->signalError(apString);
}

void Visitor::visit_children(Method::Array<Method *> &methods) {
    for (unsigned int i = 0; i < methods.size; ++i)
        visit_item(methods.data[i]);
}

void HashTable::arrayInserts(lua_State *state, unsigned int first, unsigned int last, HksObject *values) {
    if (m_arraySize < last)
        setArraySize(state, last + 1);
    for (unsigned int i = 0; i < last - first + 1; ++i, ++values) {
        m_arrayPart[first - 1 + i] = *values;
        GC_WRITE_BARRIER(state->m_global->m_collector, this, values);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *luaL_checklstring(lua_State *apLua_State, int aiValue, unsigned __int64 *apValue) {
    return hksi_luaL_checklstring(apLua_State, aiValue, apValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onAssignmentBodyEnd(const unsigned int numExpressions) {
    m_assignmentSkipStore = 0;
    const unsigned int numVariables = getTopFun().m_assignLHS.getSize();
    HksDynamicVector<FunctionGenerationState::TypeInfo, 4, 2> & typing = getTopFun().m_expListStack.getTop().m_listTyping;
    if (numExpressions != numVariables) {
        const int filledWithNil = fixExpressionForAssignment(numVariables, numExpressions);
        if (getTopExp().m_inferredType == TSTRUCT)
            typing.push(FunctionGenerationState::TypeInfo(getTopExp().m_inferredProto));
        else if (getTopExp().m_inferredType != TNONE)
            typing.push(FunctionGenerationState::TypeInfo(getTopExp().m_inferredType));
        else
            typing.push(FunctionGenerationState::TypeInfo());
        if (numExpressions > numVariables) {
            getTopFun().m_firstFreeReg -= numExpressions - numVariables;
            for (unsigned int i = 0; i < numExpressions - numVariables; ++i)
                typing.decrement();
        } else {
            for (unsigned int i = 0; i < numVariables - numExpressions; ++i) {
                if (filledWithNil)
                    typing.push(FunctionGenerationState::TypeInfo(TNIL));
                else
                    typing.push(FunctionGenerationState::TypeInfo());
            }
        }
    } else {
        setOneReturn(getTopExp());
        storeVariable(getTopFun().m_assignLHS.getTop(), getTopExp());
        m_assignmentSkipStore = 1;
    }
    getExpStack().decrement();
}

int BytecodeReader::readConstants(Method *method) {
    int success;
    unsigned int count;
    {
        int value = 0;
        success = m_reader.readInt(value);
        count = value;
    }
    method->constants.size = count;
    if (success && count) {
        method->constants.data = static_cast<HksObject *>(getMemoryNoHeader(m_state, count * sizeof(HksObject), Alloc_IFunction_Constants));
        memset(method->constants.data, 0, method->constants.size * sizeof(HksObject));
        for (unsigned int i = 0; success && i < method->constants.size; ++i) {
            HksObject & constant = method->constants.data[i];
            unsigned char type;
            {
                unsigned char value = NUM_TYPE_OBJECTS;
                success = success && m_reader.readByte(value);
                type = value;
            }
            switch (type) {
            case TNIL:
                constant.t = TNIL;
                break;
            case TBOOLEAN: {
                unsigned char value = 0;
                success = success && m_reader.readByte(value);
                constant.t = TBOOLEAN;
                constant.v.boolean = value;
                break;
            }
            case TLIGHTUSERDATA:
                if (m_compilerSettings->getIntLiteralsEnabled() & HksCompilerSettings::INT_LITERALS_LUD) {
                    unsigned __int64 value = 0;
                    success = success && m_reader.readSize(value);
                    constant.t = TLIGHTUSERDATA;
                    constant.v.ptr = reinterpret_cast<void *>(value);
                } else {
                    signalError("lightuserdata constant without lightuserdata int literals enabled");
                }
                break;
            case TNUMBER: {
                float value = 0.0f;
                success = success && m_reader.readNumber(value);
                constant.t = TNUMBER;
                constant.v.number = value;
                break;
            }
            case TSTRING: {
                InternString * value = 0;
                success = success && m_reader.readString(value);
                constant.t = TSTRING;
                constant.v.str = value;
                break;
            }
            default:
                signalError("bad constant");
                return 0;
            }
        }
    } else {
        method->constants.data = 0;
    }
    return success;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const luaL_Reg mathFunctions[] = {
    {"abs", math_abs},
    {"acos", math_acos},
    {"asin", math_asin},
    {"atan", math_atan},
    {"atan2", math_atan2},
    {"ceil", math_ceil},
    {"cos", math_cos},
    {"cosh", math_cosh},
    {"deg", math_deg},
    {"exp", math_exp},
    {"floor", math_floor},
    {"fmod", math_fmod},
    {"frexp", math_frexp},
    {"ldexp", math_ldexp},
    {"log", math_log},
    {"log10", math_log10},
    {"max", math_max},
    {"min", math_min},
    {"modf", math_modf},
    {"pow", math_pow},
    {"rad", math_rad},
    {"random", math_random},
    {"randomseed", math_randomseed},
    {"sqrt", math_sqrt},
    {"sin", math_sin},
    {"sinh", math_sinh},
    {"tan", math_tan},
    {"tanh", math_tanh},
    {0, 0},
};

int luaopen_math(lua_State * state) {
    hksL_register(state, "math", mathFunctions, 1);
    hksi_lua_pushnumber(state, 3.14159265358979323846f);
    hksi_lua_setfield(state, -2, "pi");
    hksi_lua_pushnumber(state, static_cast<float>(HUGE_VAL));
    hksi_lua_setfield(state, -2, "huge");
    hksi_lua_getfield(state, -1, "fmod");
    hksi_lua_setfield(state, -2, "mod");
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void DebugInstance::SteppingCallHandler(lua_State *state) {
    m_owner->getStackLevelLineNum(state->m_callStack.getLevel()) = 0;
    if (m_DebuggerLevel == 0 && m_owner->m_runMode != Debugger::RUN_CONTINUE) {
        if (!m_owner->m_targetState || state == m_owner->m_targetState)
            ++m_owner->m_targetCallstackLevel;
    }
}

void CompilerLexer::readToken() {
    m_lastLineNumber = m_lineNumber;
    if (m_nextToken != TK_EOS) {
        m_curToken = m_nextToken;
        m_nextToken = CompilerToken(TK_EOS);
    } else {
        m_curToken = getToken();
    }
}

int GarbageCollector::stepIncremental(lua_State *apLua_State, GC_Call_Type aeGC_Call_Type, int aiValue) {
    if (m_gcPolicy && m_gcPolicy(m_mainState) != 0)
        return 0;
    if (aiValue != 0)
        m_stepLimit = m_unit * aiValue;
    int iTarget = m_target;
    m_stepsLeft = m_stepLimit;
    m_target = 1;
    int iIncrement = increment(apLua_State, aeGC_Call_Type, aiValue);
    m_target = iTarget;
    return iIncrement;
}

int StructProto::isEqual(const StructProto *other) const {
    if (m_name != other->m_name)
        return 0;
    if (m_slotsSize != other->m_slotsSize)
        return 0;
    if (m_hasMeta != other->m_hasMeta)
        return 0;
    if (m_hasBacking != other->m_hasBacking)
        return 0;
    for (unsigned __int64 i = 0; i < m_slotsSize; ++i) {
        const StructSlot & a = m_slots[i];
        const StructSlot & b = other->m_slots[i];
        if (a.m_name != b.m_name || a.m_protoIndex != b.m_protoIndex || a.m_type != b.m_type || a.m_specialSlot != b.m_specialSlot || a.m_slotIndex != b.m_slotIndex || a.m_slotPosIndex != b.m_slotPosIndex)
            return 0;
    }
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void HksCompilerSettings::setStrip(const char **apString) {
    m_stripNames = apString;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

void LuaObject::Sort() {
    LuaObject table = m_state->GetGlobals()["table"];
    LuaObject sort = table["sort"];
    LuaFunction<void> function(sort);
    function(*this);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

float luaL_checknumber(lua_State *apLua_State, int aiValue) {
    float fHksi_lua_tonumber = hksi_lua_tonumber(apLua_State, aiValue);
    if (fHksi_lua_tonumber == 0.0f && hksi_lua_isnumber(apLua_State, aiValue) == 0)
        luaL_typerror(apLua_State, aiValue, "number");
    return fHksi_lua_tonumber;
}

unsigned __int64 HksCompilerSettings::getStripSize() const {
    if (!m_stripNames)
        return 0;
    unsigned __int64 size = 0;
    for (const char ** name = m_stripNames; *name; ++name)
        ++size;
    return size;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Visitor::visit_children(CallStack &stack) {
    for (CallStack::ActivationRecord * record = stack.m_records; record < stack.m_current; ++record)
        visit_item(*record);
}

static rg_state * findPrevious(rg_state *state, rg_state *target) {
    while (state->out0 != target)
        state = state->out0;
    return state;
}

void Parser::parseRepeat(unsigned int auiValue) {
    m_acceptor->onRepeatStart();
    m_lexer->readToken();
    m_acceptor->onRepeatBodyStart();
    parseChunk();
    m_acceptor->onRepeatBodyEnd();
    checkExectedClosing(0x400010, 0x400014, auiValue);
    m_acceptor->onRepeatConditionalStart();
    parseConditional();
    m_acceptor->onRepeatConditionalEnd();
    m_acceptor->onRepeatEnd();
}

HksObject gettable_event_string_outofline_other(lua_State *state, HksObject object, HksObject key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = getmetatable_register(state, object);
    if (!metatable)
        metamethodIndexError(state, RegType(object));
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        metamethodIndexError(state, RegType(object));
    return gettable_event_string_outofline_tail(state, object, key, pc, handler, level);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::GetMetaTable() const {
    LuaObject result(m_state);
    hks_obj_getmetatable(GetCState(), &m_object, &result.m_object);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Debugger::Register(lua_State *state) {
    void * memory = Allocate(0, 0, sizeof(DebugInstance));
    DebugInstance * instance = memory ? new (memory) DebugInstance(this, state) : 0;
    state->m_global->m_debugger = instance;
    instance->m_next = m_head;
    m_head = instance;
    instance->OnRegister(state);
}

// The caller's line becomes negative, so that the rest of it is no new line.
void DebugInstance::Return(lua_State *state, bool isYield) {
    if (m_DebuggerLevel != 0)
        return;
    if (!m_owner->isActive())
        return;
    if (m_owner->m_runMode == Debugger::RUN_CONTINUE)
        return;
    int level = state->m_callStack.getLevel();
    if (level != 0) {
        int & line = m_owner->getStackLevelLineNum(level - 1);
        line = -line;
    }
    if (!m_owner->m_targetState || state == m_owner->m_targetState) {
        --m_owner->m_targetCallstackLevel;
        if (m_owner->m_targetCallstackLevel < 0 && !isYield)
            m_owner->m_targetState = 0;
    }
}

int CompilerLexer::bufferLiteralType() {
    const char *pBuffer = m_currentBuffer.getBuffer();
    unsigned __int64 uiDataLen = m_currentBuffer.getDataLen();
    if (uiDataLen >= 6 && *pBuffer == 48 && tolower(pBuffer[1] != 120) == 0 && tolower(pBuffer[uiDataLen + -3]) == 104) {
        if (tolower(pBuffer[uiDataLen + -2]) == 105)
            return 0x400020;
        return tolower(pBuffer[uiDataLen + -2]) == 108 ? 0x400021 : 0x40001F;
    }
    return 0x40001F;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_checkoption(lua_State *state, int narg, const char *def, const char * const * const list) {
    int i = 0;
    const char * name = luaL_optlstring(state, narg, 0, 0);
    if (!name) {
        if (!def)
            return luaL_typerror(state, narg, "string");
        name = def;
    }
    while (list[i] && strcmp(list[i], name) != 0)
        ++i;
    if (!list[i]) {
        char message[64];
        hkss_stringPrint(message, sizeof(message), "invalid option '%s'", name);
        luaL_argerror(state, narg, message);
        return 0;
    }
    return i;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Visitor::visit_children(CallStack::ActivationRecord &arActivationRecord) {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_rawset(lua_State *state, const HksObject *object, const HksObject *key, const HksObject *value) {
    if (objectType(object) == TTABLE)
        object->v.table->tableInsert(state, key, value);
    else
        object->v.tstruct->insert(state, key, value);
}

HksStateSettings::HksStateSettings() {
    m_allocator = hks_defaultAllocator;
    m_allocatorData = 0;
    m_panicFunction = hksDefaultPanic;
    m_gcPause = 100;
    m_logFunction = hksDefaultLogger;
    m_gcStepMul = 10;
    m_initialRegistrySize = 8;
    m_initialGlobalSize = 8;
    m_initialStringTableSize = 128;
    m_name = "Main State";
    m_heapAssertionFrequency = -1;
    m_debugObject = 0;
    m_compilerSettings = getDefaultCompilerSettings();
    m_gcPolicy = 0;
    m_bytecodeSharingMode = HKS_BYTECODE_SHARING_OFF;
    m_bytecodeDumpEndianness = HKS_BYTECODE_BIG_ENDIAN;
    m_gcWeakStackSize = 32;
}

static const luaL_Reg tableFunctions[] = {
    {"foreach", table_foreach},
    {"foreachi", table_foreachi},
    {"concat", table_concat},
    {"insert", table_insert},
    {"remove", table_remove},
    {"maxn", table_maxn},
    {"sort", table_sort},
    {"create", table_create},
    {"getn", table_getn},
    {0, 0},
};

int luaopen_table(lua_State * state) {
    hksL_register(state, "table", tableFunctions, 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

unsigned __int64 LuaObject::ObjLen() const {
    return hks_obj_objlen(reinterpret_cast<lua_State *>(m_state), &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(GarbageCollector::ResumeStack &stack) {
    for (int i = 0; i < stack.m_numEntries; ++i)
        visit_item(stack.m_storage[i]);
}

static rg_state * findRPrevious(rg_state *state, rg_state *target) {
    while (state && state->out1 != target)
        state = state->out0;
    return state;
}

int GarbageCollector::stepNonIncremental(lua_State *apLua_State, GC_Call_Type aeGC_Call_Type) {
    if (m_gcPolicy && m_gcPolicy(m_mainState) != 0)
        return 0;
    int iTarget = m_target;
    m_target = -2147483648;
    int iIncrement = increment(apLua_State, aeGC_Call_Type, -1);
    m_target = iTarget;
    return iIncrement;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

int LuaObject::GetTableCount() const {
    int count = 0;
    for (LuaTableIterator it(*this); it.IsValid(); it.Next())
        ++count;
    return count;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int Debugger::CountRegisteredStates() const {
    int count = 0;
    for (DebugInstance * instance = m_head; instance; instance = instance->m_next)
        ++count;
    return count;
}

static int base_load(lua_State *state) {
    const char * chunkName = luaL_optlstring(state, 2, "=(load)", 0);
    luaL_checktype(state, 1, LUA_TFUNCTION);
    base_load_reader_userdata userData;
    hksi_lua_pushlstring(state, "", 0);
    userData.ref_string = luaL_ref(state, LUA_REGISTRYINDEX);
    hksi_lua_pushvalue(state, 1);
    userData.ref_func = luaL_ref(state, LUA_REGISTRYINDEX);
    int status = lua_load(state, base_load_reader, &userData, chunkName);
    luaL_unref(state, LUA_REGISTRYINDEX, userData.ref_string);
    luaL_unref(state, LUA_REGISTRYINDEX, userData.ref_func);
    if (status == 0)
        return 1;
    hksi_lua_pushnil(state);
    hksi_lua_insert(state, -2);
    return 2;
}

// True for a name with a colon, whose function gets self.
int Parser::parseFunctionName() {
    checkCurrentToken(TK_NAME);
    m_acceptor->onFunctionFirstName(m_lexer->getCurrentToken().getStr());
    m_lexer->readToken();
    for (CompilerLexer * lexer = m_lexer; lexer->getCurrentToken() == '.'; lexer = m_lexer) {
        lexer->readToken();
        checkCurrentToken(TK_NAME);
        m_acceptor->onFunctionNameField(m_lexer->getCurrentToken().getStr());
        m_lexer->readToken();
    }
    if (testNext(m_lexer, ':')) {
        checkCurrentToken(TK_NAME);
        m_acceptor->onFunctionNeedsSelf(m_lexer->getCurrentToken().getStr());
        m_lexer->readToken();
        return 1;
    }
    return 0;
}

HksObject gettable_event_string_outofline_tail(lua_State *state, HksObject object, HksObject key, const hksInstruction *pc, HksObject handler, unsigned int level) {
    if (RegType(handler) == TCFUNCTION || RegType(handler) == TIFUNCTION) {
        hksi_lua_checkstack(state, 3);
        S_API_STACK_PUSH_KR(state, handler, object, key);
        vm_call(state, 2, 1, pc);
        return S_API_STACK_POP(state);
    }
    if (level == 0)
        hksi_luaL_error(state, "loop in gettable");
    return gettable_event_string(state, handler, key, pc, level - 1);
}

void Visitor::visit_children(ResumeData_Entry &arResumeData_Entry) {
    switch (arResumeData_Entry.Userdata.h.m_type) {
    case TCFUNCTION:
        visit_item(arResumeData_Entry.CClosure);
        break;
    case TIFUNCTION:
        visit_item(arResumeData_Entry.Closure);
        break;
    case TTHREAD:
        visit_item(arResumeData_Entry.State);
        break;
    case TUSERDATA:
        visit_item(arResumeData_Entry.Userdata);
        break;
    case TTABLE:
        visit_item(arResumeData_Entry.HashTable);
        break;
    }
}

static int debug_setmetatable(lua_State *state) {
    luaL_checkany(state, 1);
    luaL_argcheck(state, hksi_lua_isnil(state, 2) || hksi_lua_istable(state, 2) || hksi_hks_isstruct(state, 2), 2, "nil, table or struct expected");
    hksi_lua_settop(state, 2);
    hksi_lua_setmetatable(state, 1);
    hksi_lua_pushboolean(state, 1);
    return 1;
}

static int io_read(lua_State *state) {
    if (hksi_lua_gettop(state) > 0 && hksi_lua_isuserdata(state, 1))
        return luaL_error(state, "wrong #1 argument (\"*l\", \"*a\", \"*n\", number");
    getDefaultFile(state, 1);
    hksi_lua_insert(state, 1);
    return io_read_file(state);
}

void Debugger::RemoveBreakpoint(Breakpoint *apBreakpoint) {
    m_breakpoints.Remove(apBreakpoint);
}

void BytecodeWriter::dumpBlock(const void *apBuffer, unsigned __int64 aiValue) {
    if (m_status == 0) {
        int iValue = m_writer(m_state, apBuffer, aiValue, m_writerData);
        m_offset += aiValue;
        m_status = iValue;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetMetaTable(const LuaObject &arLuaObject) {
    hks_obj_setmetatable(reinterpret_cast<lua_State *>(m_state), &m_object, &arLuaObject.m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Debugger::EnableBreakpoint(Breakpoint *breakpoint) { breakpoint->setEnabled(); }

// Whether this capture is complete, so that the pattern may refer to it.
static int check_capture(rg_state *state, int capture) {
    int begun = 0;
    int ended = 0;
    while (state) {
        if (state->op == CAPTURE_START && state->value == capture)
            begun = 1;
        if (state->op == CAPTURE_END && state->value == capture) {
            ended = 1;
            break;
        }
        state = state->out0;
    }
    return ended & begun;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::CreateTable(const char *name) {
    LuaObject result = m_state->CreateTable(0, 0);
    lua_pop(GetCState(), 1);
    SetByType<const char *, const LuaObject &, 0>(name, result);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

CodeGenerator::StructChainResult CodeGenerator::resolveStructWrite(const StructProto *proto, InternString *name, StructResolutionChain &chain) {
    StructChainResult result = SLOT_UNREACHABLE;
    const StructSlot * slot = proto->findSlot(name);
    if (slot) {
        if (!chain.m_chain.canPush())
            return SLOT_RUNTIME;
        chain.m_chain.push(StructResolutionChain::Entry(proto, slot, 0));
        const HksObjectType type = getKnownType(slot);
        const StructProto * slotProto = 0;
        if (type == TSTRUCT)
            slotProto = slot->getProto(m_state);
        if (chain.m_resultType != TNONE && (chain.m_resultType != type || chain.m_resultProto != slotProto))
            return SLOT_RUNTIME;
        chain.m_resultProto = slotProto;
        chain.m_resultType = type;
        result = SLOT_FOUND;
    } else {
        if (proto->hasBacking())
            return SLOT_RUNTIME;
        if (!proto->hasMeta())
            return SLOT_UNREACHABLE;
        chain.m_chain.push(StructResolutionChain::Entry(proto, 0, 0));
    }

    if (proto->hasMeta()) {
        const StructSlot * metaSlot = proto->getMetaSlot();
        const unsigned __int64 size = chain.m_chain.getSize();
        const int isConsistentTypes = chain.m_isConsistentTypes;
        const HksObjectType resultType = chain.m_resultType;
        const StructProto * resultProto = chain.m_resultProto;
        if (!chain.m_chain.canPush())
            return SLOT_RUNTIME;
        chain.m_chain.push(StructResolutionChain::Entry(proto, metaSlot, 1));
        if (metaSlot->getType() != TSTRUCT)
            return SLOT_RUNTIME;
        const StructProto * metaProto = metaSlot->getProto(m_state);
        const StructSlot * indexSlot = metaProto->findSlot(m_state, M_NEWINDEX);
        if (indexSlot) {
            if (!chain.m_chain.canPush())
                return SLOT_RUNTIME;
            chain.m_chain.push(StructResolutionChain::Entry(metaProto, indexSlot, 1));
            if (indexSlot->getType() != TSTRUCT)
                return SLOT_RUNTIME;
            const StructChainResult next = resolveStructWrite(indexSlot->getProto(m_state), name, chain);
            if (next == SLOT_FOUND)
                return next;
            if (next == SLOT_RUNTIME)
                return next;
            if (next == SLOT_UNREACHABLE)
                return SLOT_RUNTIME;
        } else {
            if (metaProto->hasBacking())
                return SLOT_RUNTIME;
            for (unsigned __int64 extra = chain.m_chain.getSize() - size; extra > 0; --extra)
                chain.m_chain.decrement();
            chain.m_isConsistentTypes = isConsistentTypes;
            chain.m_resultProto = resultProto;
            chain.m_resultType = resultType;
            return result;
        }
    }
    return result;
}

const CompilerToken &CompilerLexer::getCurrentToken() const {
    return m_curToken;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void HksStateSettings::setDefaultCompilerSettings(HksCompilerSettings aHksCompilerSettings) {
    HksCompilerSettings &kDefaultCompilerSettings = getDefaultCompilerSettings();
    kDefaultCompilerSettings = aHksCompilerSettings;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int io_lines_iterator(lua_State *state) {
    io_file_handle * handle = static_cast<io_file_handle *>(hksi_lua_touserdata(state, lua_upvalueindex(1)));
    int close = hksi_lua_tointeger(state, lua_upvalueindex(2));
    HksFile * file = handle->f;
    if (close == -1)
        return luaL_error(state, "already at the end of the iterator");
    if (!file)
        return luaL_error(state, "file already closed");
    if (io_readline(state, file)) {
        if (close) {
            hksf_fclose(file, true);
            handle->f = 0;
        }
        hksi_lua_pushinteger(state, -1);
        hksi_lua_replace(state, lua_upvalueindex(2));
    }
    return 1;
}

void Visitor::visit_children(ResumeData_State &arResumeData_State) {
    visit_item(arResumeData_State.m_state);
    visit_item(arResumeData_State.m_pending);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_rawseti(lua_State *state, const HksObject *object, int index, const HksObject *value) {
    if (objectType(object) == TTABLE)
        object->v.table->insertInteger(state, index, value);
    else
        object->v.tstruct->ensureBackTableForArrayInsert(state, 0, 0, index)->insertInteger(state, index, value);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int GarbageCollector::setStepMul(int aiValue) {
    int iStepMultiplier = m_stepMultiplier;
    if (aiValue > 0) {
        m_stepMultiplier = aiValue;
        m_target = 1;
        m_stepLimit = m_unit * aiValue;
        m_stepsLeft = m_stepLimit;
    } else {
        m_stepMultiplier = 1;
        m_target = -2147483648;
        m_stepLimit = m_unit;
        m_stepsLeft = m_unit;
    }
    return iStepMultiplier;
}

static int debug_setupvalue(lua_State *state) {
    luaL_checktype(state, 1, LUA_TFUNCTION);
    int index = luaL_checkinteger(state, 2);
    luaL_checkany(state, 3);
    hksi_lua_settop(state, 3);
    if (hksi_lua_iscfunction(state, 1))
        return 0;
    const char * name = lua_setupvalue(state, 1, index);
    if (!name)
        hksi_lua_pushnil(state);
    else
        hksi_lua_pushlstring(state, name, strlen(name));
    return 1;
}

void Debugger::DisableBreakpoint(Breakpoint *breakpoint) { breakpoint->setDisabled(); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksCompilerSettings &HksStateSettings::getDefaultCompilerSettings() {
    return s_defaultCompilerSettings;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::CreateTable(const int index) {
    LuaObject result = m_state->CreateTable(0, 0);
    lua_pop(GetCState(), 1);
    SetByType<const int, const LuaObject &, 0>(index, result);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

char CompilerLexer::advanceAndSave() {
    char character = m_reader.getNext();
    if (!m_currentBuffer.push(character))
        m_compilerState->signalError("lexical element too long", CompilerToken(0));
    return character;
}

void DebugInstance::Poll(lua_State *state, const hksInstruction *pc, HksObject *& base) {
    if (m_DebuggerLevel == 0) {
        m_activeState = state;
        m_DebuggerLevel = 1;
        m_activePC = pc;
        if (m_owner->OnPoll(this)) {
            SaveStateForDebugging(state, pc);
            m_owner->OnPaused(this);
            RestoreStateAfterDebugging(state);
            base = state->m_apistack.base;
        }
        --m_DebuggerLevel;
        m_activeState = 0;
    }
}

// Writes a prototype with all that its slots need. What is written already is a key of the table.
void StructProto::dumpPrototype(lua_State *state, HashTable *dumped, BytecodeWriter *writer, const StructProto *proto) {
    HksObject index;
    index.v.ptr = reinterpret_cast<void *>(static_cast<unsigned __int64>(proto->m_protoIndex));
    index.t = TLIGHTUSERDATA;
    HksObject value = dumped->getValue(&index);
    if (objectType(&value) != TNIL)
        return;
    value.v.ptr = reinterpret_cast<void *>(static_cast<unsigned __int64>(proto->m_protoIndex));
    value.t = TLIGHTUSERDATA;
    index.v.boolean = 1;
    index.t = TBOOLEAN;
    dumped->tableInsert(state, &value, &index);

    writer->dumpString(proto->m_name);
    writer->dumpSize(proto->m_protoIndex);
    writer->dumpInt(proto->m_hasMeta);
    writer->dumpInt(proto->m_hasBacking);
    writer->dumpSize(proto->m_slotsSize);
    for (unsigned __int64 i = 0; i < proto->m_slotsSize; ++i) {
        const StructSlot & slot = proto->m_slots[i];
        writer->dumpString(slot.m_name);
        writer->dumpSize(slot.m_protoIndex);
        writer->dumpInt(slot.m_type);
        writer->dumpInt(slot.m_specialSlot);
        writer->dumpSize(slot.m_slotPosIndex);
    }
    for (unsigned __int64 i = 0; i < proto->m_slotsSize; ++i) {
        const StructSlot & slot = proto->m_slots[i];
        if (slot.m_type == TSTRUCT)
            dumpPrototype(state, dumped, writer, StructUtil::findProto(state, slot.m_protoIndex));
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_checkstack(lua_State *apLua_State, int aiValue, const char *apString) {
    if (aiValue > 0 && &apLua_State->m_apistack.top[aiValue] > apLua_State->m_apistack.alloc_top)
        apLua_State->m_callStack.growApiStack(apLua_State, aiValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Visitor::visit_children(ResumeData_Table &arResumeData_Table) {
    visit_item(arResumeData_Table.m_table);
}

Breakpoint *Debugger::FindBreakpoint(const char *apString, int aiValue) {
    return m_breakpoints.Find(apString, aiValue);
}

HksObject gettable_event_number_outofline_table(lua_State *state, HksObject object, float key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = RegTable(object)->m_meta;
    if (!metatable)
        return NilValue;
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        return NilValue;
    return gettable_event_number_outofline_tail(state, object, key, pc, handler, level);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::CreateTable(const LuaObject &key) {
    LuaObject result = m_state->CreateTable(0, 0);
    lua_pop(GetCState(), 1);
    SetByType<const LuaObject &, const LuaObject &, 0>(key, result);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

lua_State *lua_newstate(void *(*apValue)(void *, void *, unsigned __int64, unsigned __int64), void *apBuffer) {
    HksStateSettings kHksStateSettings;
    kHksStateSettings.m_allocator = apValue;
    kHksStateSettings.m_allocatorData = apBuffer;
    return hksi_hks_newstate(kHksStateSettings);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Visitor::visit_children(ResumeData_Closure &arResumeData_Closure) {
    visit_item(arResumeData_Closure.m_closure);
}

void Debugger::AddBreakpoint(Breakpoint *breakpoint) {
    m_breakpoints.Add(breakpoint);
    breakpoint->setEnabled();
}

// Between the brackets of a long string are equals signs. Returns their number, or a negative value if the second bracket is missing.
int CompilerLexer::skipStringSeparator(const char bracket) {
    int count = 0;
    while (m_reader.hasMore() && m_reader.peekNext() == '=') {
        ++count;
        advanceAndSave();
    }
    char next = m_reader.hasMore() ? m_reader.peekNext() : 0;
    if (next == bracket)
        return count;
    return -1 - count;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_checkstack(lua_State *apLua_State, int aiValue, const char *apString) {
    hksi_luaL_checkstack(apLua_State, aiValue, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Parser::parseFunctionBody(const int needsSelf, const unsigned int line) {
    m_acceptor->onFunctionBodystatStart(needsSelf, line);
    checkExpectedToken('(');
    if (m_lexer->getCurrentToken() != ')') {
        m_acceptor->onFunctionArglistStart();
        int isLast = 0;
        do {
            switch (m_lexer->getCurrentToken().getId()) {
            case TK_DOTS:
                m_acceptor->onFunctionParamVararg();
                m_lexer->readToken();
                isLast = 1;
                break;
            case TK_NAME: {
                InternString * name = m_lexer->getCurrentToken().getStr();
                if (m_lexer->peekNextToken() == ':') {
                    m_lexer->readToken();
                    m_lexer->readToken();
                    checkCurrentToken(TK_NAME);
                    m_acceptor->onFunctionParamTyped(name, m_lexer->getCurrentToken().getStr());
                } else {
                    m_acceptor->onFunctionParam(name);
                }
                m_lexer->readToken();
                break;
            }
            default:
                signalError("<name> or \"...\" expected");
                break;
            }
        } while (!isLast && testNext(m_lexer, ','));
        m_acceptor->onFunctionArglistEnd();
    } else {
        m_acceptor->onFunctionArglistEmpty();
    }
    checkExpectedToken(')');
    m_acceptor->onFunctionBodyStart();
    parseChunk();
    m_acceptor->onFunctionBodyEnd();
    checkExectedClosing(TK_FUNCTION, TK_END, line);
    m_acceptor->onFunctionBodystatEnd();
}

void Visitor::visit_children(ResumeData_CClosure &arResumeData_CClosure) {
    visit_item(arResumeData_CClosure.m_cclosure);
}

// The settings with which the virtual machine was built.
void Debugger::pushBuildInfo(lua_State *state) {
#define PUSH_STRING(name, value) hksi_lua_pushlstring(state, value, sizeof(value) - 1); hksi_lua_setfield(state, -2, name)
#define PUSH_NUMBER(name, value) hksi_lua_pushinteger(state, value); hksi_lua_setfield(state, -2, name)
#define PUSH_BOOLEAN(name, value) hksi_lua_pushboolean(state, value); hksi_lua_setfield(state, -2, name)
    hksi_lua_createtable(state, 0, 0);
    PUSH_STRING("Platform", "win64");
    PUSH_NUMBER("Endianness", 1);
    PUSH_BOOLEAN("Hks Number Integral", 0);
    PUSH_NUMBER("void*", sizeof(void *));
    PUSH_NUMBER("HksNumber", sizeof(float));
    PUSH_NUMBER("HksInteger", sizeof(int));
    PUSH_NUMBER("HksObject", sizeof(HksObject));
    PUSH_NUMBER("hksInstruction", sizeof(hksInstruction));
    PUSH_NUMBER("HksValue", sizeof(HksValue));
    PUSH_STRING("Build Config", "release");
    PUSH_STRING("HKS_VERSION", "$release");
    PUSH_STRING("HKS_BUILDNO", "$build");
    PUSH_BOOLEAN("HKS_SELF", 0);
    PUSH_BOOLEAN("HKS_UI64API", 0);
    PUSH_BOOLEAN("HKS_WITHDOUBLES", 0);
    PUSH_BOOLEAN("HKS_LUAPLUS", 1);
    PUSH_BOOLEAN("LUA_COMPAT_VARARG", 1);
    PUSH_BOOLEAN("HKS_INSTRUCTION_PROFILE", 0);
    PUSH_BOOLEAN("HKS_INSTRUCTION_DISPATCH_PROFILE", 0);
    PUSH_BOOLEAN("HKS_GETGLOBAL_MEMOIZATION", 1);
    PUSH_BOOLEAN("HKS_WITHASSERTS", 0);
    PUSH_BOOLEAN("HKS_ASSERT_OPCODES", 0);
    PUSH_BOOLEAN("HKS_WITHAPIASSERTS", 0);
    PUSH_BOOLEAN("HKS_STRUCTURE_EXTENSION_ON", 1);
    PUSH_BOOLEAN("HKS_DEBUG_HOOKS", 0);
    PUSH_BOOLEAN("HKS_DEBUGGER", 0);
    PUSH_BOOLEAN("HKS_SCRUB_MEMORY", 0);
    PUSH_BOOLEAN("HKS_SCRIPT_PROFILER", 0);
    PUSH_BOOLEAN("HKS_RUNTIME_PROFILER", 0);
    PUSH_BOOLEAN("HKS_PROFILER", 0);
    PUSH_BOOLEAN("HKS_HEAP_ASSERTIONS", 0);
#undef PUSH_BOOLEAN
#undef PUSH_NUMBER
#undef PUSH_STRING
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetBoolean(const char *name, const bool value) { SetByType<const char *, const bool, 0>(name, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int debug_traceback(lua_State *state) {
    lua_State * thread = state;
    if (hksi_lua_type(state, 1) == LUA_TTHREAD) {
        thread = hksi_lua_tothread(state, 1);
        hksi_lua_remove(state, 1);
    }
    if (hksi_lua_isfunction(state, 1)) {
        hksi_lua_settop(state, 1);
        return 1;
    }
    int level = luaL_optinteger(state, 2, state == thread);
    if (hksi_lua_isstring(state, 1)) {
        hksi_lua_settop(state, 1);
        hksi_lua_pushlstring_forceinlined(state, "\n", 1);
        hks_traceback(state, thread, level, 10);
        lua_concat(state, 3);
    } else {
        hks_traceback(state, thread, level, 10);
    }
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int gcDisabledPolicy(lua_State *) { return 1; }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int base_print(lua_State *state) {
    int count = hksi_lua_gettop(state);
    for (int i = 1; i <= count; ++i) {
        hksi_lua_getglobal(state, "tostring");
        hksi_lua_pushvalue(state, i);
        lua_call(state, 1, 1);
        const char * string = hksi_lua_tostring(state, -1);
        if (!string)
            return luaL_argerror(state, i, "tostring did not return a string to print");
        printf("%s", string);
        if (i < count)
            printf("\t");
    }
    printf("\n");
    return 0;
}

void Visitor::visit_children(ResumeData_Userdata &arResumeData_Userdata) {
    visit_item(arResumeData_Userdata.m_data);
}

void GarbageCollector::markTRegister(HksObject object, VisitData_Header *previous, unsigned __int64 depth) {
    switch (RegType(object)) {
    case TSTRING:
        if (markInternString(RegString(object)))
            decrementCheckIncrement(m_costs.m_markObject, previous);
        break;
    case TTHREAD:
        markState_extend(RegThread(object), previous, depth);
        break;
    case TTABLE:
        markTable_extend(RegTable(object), previous, depth);
        break;
    case TUSERDATA:
        markUserdata_extend(RegUserdata(object), previous, depth);
        break;
    case TIFUNCTION:
        markClosure_extend(RegIfunction(object), previous, depth);
        break;
    case TCFUNCTION:
        markCClosure_extend(RegCfunction(object), previous, depth);
        break;
    case TSTRUCT:
        markStruct_extend(RegStruct(object), previous, depth);
        break;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetBoolean(const int index, const bool value) { SetByType<const int, const bool, 0>(index, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hksi_luaL_checktype(lua_State *apLua_State, int aiValue, int aiValue2) {
    if (hksi_lua_type(apLua_State, aiValue) != aiValue2)
        hksi_luaL_typerror(apLua_State, aiValue, hksi_lua_typename(apLua_State, aiValue2));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// The links that are still open lead to the new state; then its own links are open.
static void patchout_handling(rg_state *** links, rg_state *state, rg_state ** link0, rg_state ** link1) {
    if (links[0])
        *links[0] = state;
    if (links[1])
        *links[1] = state;
    links[0] = link0;
    links[1] = link1;
}

void CodeGenerator::onConditionalStart() {
    getExpStack().increment();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_State * hksi_hks_newstate(const HksStateSettings &settings) {
    HksGlobal * global = static_cast<HksGlobal *>(settings.m_allocator(settings.m_allocatorData, 0, 0, sizeof(HksGlobal)));
    memset(global, 0, sizeof(HksGlobal));
    global->m_heapAssertionFrequency = settings.m_heapAssertionFrequency;
    global->m_logFunction = settings.m_logFunction;
    global->m_panicFunction = settings.m_panicFunction;
    global->m_compilerSettings = settings.m_compilerSettings;
    global->m_bytecodeSharingMode = settings.m_bytecodeSharingMode;
    global->m_bytecodeDumpEndianness = settings.m_bytecodeDumpEndianness;
    global->m_memory.init(settings.m_allocator, settings.m_allocatorData);

    lua_State * state = global->m_memory.allocateMainState();
    memset(&state->m_global, 0, sizeof(lua_State) - sizeof(ChunkHeader));
    global->m_root = state;
    state->m_global = global;
    state->m_status = lua_State::RUNNING;
    global->m_tableVersionInitializer = 1;
    global->m_collector.initialize(state, settings.m_gcPause, settings.m_gcStepMul, gcDisabledPolicy, settings.m_gcWeakStackSize);
    init_state_common(state, state);
    global->m_stringTable.init(state, settings.m_initialStringTableSize);

    state->m_global->m_registry.v.table = HashTable::Create(state, 0, settings.m_initialRegistrySize);
    state->m_global->m_registry.t = TTABLE;
    state->m_global->m_structProtoByName = HashTable::Create(state, 0, 16);
    state->m_global->m_protoList.m_protoList = static_cast<StructProto **>(getMemoryNoHeader(state, 16 * sizeof(StructProto *), Alloc_Struct_Proto_List));
    state->m_global->m_protoList.m_protoSize = 0;
    state->m_global->m_protoList.m_protoAllocSize = 16;
    state->globals.v.table = HashTable::Create(state, 0, settings.m_initialGlobalSize);
    state->globals.t = TTABLE;
    global->m_staticStringCache.initialize(state);

    hksi_hks_setname(state, settings.m_name);
    state->m_global->m_collector.setGCPolicy(settings.m_gcPolicy);
    hksi_lua_gc(state, LUA_GCRESTART, 1);
    return state;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void HashTable::insertNumber(lua_State *state, const float key, const HksObject *value) {
    int index;
    if (hks_getIntegerValue(key, index) && index > 0) {
        --index;
        if (static_cast<unsigned int>(index) < m_arraySize) {
            m_arrayPart[static_cast<unsigned int>(index)] = *value;
            GC_WRITE_BARRIER(state->m_global->m_collector, this, value);
            return;
        }
    }
    HksObject object;
    object.t = TNUMBER;
    object.v.number = key;
    insert(state, &object, value);
    GC_WRITE_BARRIER(state->m_global->m_collector, this, value);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetBoolean(const LuaObject &key, const bool value) { SetByType<const LuaObject &, const bool, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(Method::DebugInfo *info) {
    visit_item(info->lineInfo);
    visit_item(info->upvalInfo);
    visit_item(info->source);
    visit_item(info->localInfo);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksObject hks_obj_rawget_array(lua_State *, const HksObject *object, int index) {
    if (objectType(object) == TTABLE)
        return object->v.table->getValueFromArrayPart(index);
    return object->v.tstruct->getArrayValue(index);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int DebugInstance::isActive() const {
    return m_owner->isActive();
}

static int io_lines_file(lua_State *state) {
    hksi_lua_pushvalue(state, 1);
    hksi_lua_settop(state, 1);
    hksi_lua_pushinteger(state, 0);
    hks_pushcclosure(state, io_lines_iterator, 2, "io_lines_iterator", 1, 0);
    return 1;
}

void CodeGenerator::onConditionalEnd() {
    ExpDescription & condition = getExpStack().pop();
    if (condition.m_kind == VNIL)
        condition.m_kind = VFALSE;
    emitGoIfTrue(condition);
    getLoopStack().getTop().m_conditionalFalseJump = condition.m_falseExitsJumpList;
}

static int os_difftime(lua_State *state) {
    time_t end = luaL_checkinteger(state, 1);
    time_t start = luaL_checkinteger(state, 2);
    hksi_lua_settop(state, 0);
    hksi_lua_pushnumber(state, static_cast<float>(difftime(end, start)));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetInteger(const char *name, const int value) { SetByType<const char *, const int, 0>(name, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Serializer::unpersistThread() {
    lua_State * thread = hksi_lua_newthread(m_state);
    createUnpersistReference();
    unpersistNext();
    hksi_hks_setname(thread, hksi_lua_tostring(m_state, -1));
    hksi_lua_pop(m_state, 1);
    read(&thread->m_status, sizeof(thread->m_status));
    read(&thread->m_error, sizeof(thread->m_error));
    read(&thread->m_numberOfCCalls, sizeof(thread->m_numberOfCCalls));

    unsigned __int64 stackSize = readKsSize();
    hksi_luaL_checkstack(m_state, static_cast<int>(stackSize), 0);
    for (unsigned __int64 i = 0; i < stackSize; ++i)
        unpersistNext();
    int count = static_cast<int>(stackSize);
    hksi_lua_checkstack(thread, count);
    hksi_lua_xmove(m_state, thread, count);
    thread->m_apistack.base = thread->m_apistack.top - readInt();

    int callStackSize = readInt();
    for (int i = 0; i < callStackSize; ++i) {
        CallStack::ActivationRecord & record = thread->m_callStack.pushRecord(thread);
        int base = readInt();
        int pc = readInt();
        read(&record.m_tailCallDepth, sizeof(record.m_tailCallDepth));
        read(&record.m_numVarargs, sizeof(record.m_numVarargs));
        read(&record.m_numExpectedReturns, sizeof(record.m_numExpectedReturns));
        record.m_base = thread->m_apistack.bottom + base;
        if (pc == -1)
            record.m_returnAddress = 0;
        else
            record.m_returnAddress = thread->m_callStack.getLuaFunction(thread, i - 1)->m_method->instructions.data + pc;
    }
    readInt();

    int numUpvalues = readInt();
    for (int i = 0; i < numUpvalues; ++i) {
        UpValue * upvalue = unpersistUpValue(0, 0, thread);
        unpersistNext();
        __int64 offset = reinterpret_cast<__int64>(hksi_lua_touserdata(m_state, -1));
        upvalue->loc = thread->m_apistack.bottom + offset;
        hksi_lua_pop(m_state, 1);
    }
    readInt();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_checktype(lua_State *apLua_State, int aiValue, int aiValue2) {
    hksi_luaL_checktype(apLua_State, aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// Called for every instruction; returns the base of the stack, which the debugger may have moved.
HksObject * DebugInstance::LineTest(lua_State *state, const HksClosure *closure, const hksInstruction *pc, HksObject * const base) {
    if (m_DebuggerLevel != 0)
        return base;
    if (!closure->m_method->m_debug || closure->m_method->m_debug->lineInfo.size == 0)
        return base;
    int line = closure->m_method->m_debug->lineInfo.data[pc - closure->m_cache.inst];
    int level = state->m_callStack.getLevel();
    int lastLine = m_owner->getStackLevelLineNum(level);
    if (line == lastLine || line == -1)
        return base;

    m_activeState = state;
    const char * file = closure->m_method->m_debug->source ? closure->m_method->m_debug->source->getData() : 0;
    bool handled = false;
    if (lastLine != -line) {
        Breakpoint * breakpoint = m_owner->FindBreakpoint(file, line);
        if (breakpoint && breakpoint->isEnabled()) {
            SaveStateForDebugging(state, pc);
            int stopped = m_owner->OnBreakpoint(this, breakpoint);
            RestoreStateAfterDebugging(state);
            if (stopped)
                handled = true;
        }
    }
    if (!handled && m_owner->m_runMode != Debugger::RUN_CONTINUE && SteppingTest(state, line)) {
        SaveStateForDebugging(state, pc);
        m_owner->OnStepping(this);
        RestoreStateAfterDebugging(state);
    }
    m_activeState = 0;
    m_owner->getStackLevelLineNum(level) = line;
    return state->m_apistack.base;
}

HksObject gettable_event_number_outofline_struct(lua_State *state, HksObject object, float key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = RegStruct(object)->getMetatable();
    if (!metatable)
        return NilValue;
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        return NilValue;
    return gettable_event_number_outofline_tail(state, object, key, pc, handler, level);
}

void Visitor::visit_children(Method::Array<unsigned int> &arArray) {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetInteger(const int index, const int value) { SetByType<const int, const int, 0>(index, value); }

void LuaObject::SetInteger(const LuaObject &key, const int value) { SetByType<const LuaObject &, const int, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hksi_hksL_checktable(lua_State *apLua_State, int aiValue) {
    if (hksi_lua_type(apLua_State, aiValue) != 5 && hksi_lua_type(apLua_State, aiValue) != 12)
        hksi_luaL_typerror(apLua_State, aiValue, "table/struct");
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int io_lines(lua_State *state) {
    if (hksi_lua_gettop(state) > 0) {
        const char * fileName;
        HksFile * file;
        {
            void * userData;
            lua_Alloc allocator = lua_getallocf(state, &userData);
            fileName = luaL_checklstring(state, 1, 0);
            file = hksf_fopen(fileName, "r", allocator, userData);
        }
        if (!file) {
            pushstrerror(state, fileName);
            return luaL_error(state, hksi_lua_tostring(state, -2));
        }
        hksi_lua_settop(state, 0);
        createFileHandle(state, file, REGULAR);
        hksi_lua_pushinteger(state, 1);
    } else {
        getDefaultFile(state, 1);
        hksi_lua_pushinteger(state, 0);
    }
    hks_pushcclosure(state, io_lines_iterator, 2, "io_lines_iterator", 1, 0);
    return 1;
}

void Visitor::visit_children(StructProto *& proto) {
    visit_item(proto->getName());
    for (unsigned __int64 i = 0; i < proto->getSlotsSize(); ++i)
        visit_item(proto->getSlot(static_cast<unsigned char>(i))->getName());
}

void CodeGenerator::onPrimaryExpressionStart() {}

int CompilerLexer::isNewline(char acValue) {
    if (acValue != 13 && acValue != 10)
        return 0;
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetLightUserData(const char *name, void *value) { SetByType<const char *, void *, 0>(name, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

// The source is written only for the outermost function.
int BytecodeReader::readDebug(Method::DebugInfo ** debug, InternString *parentSource) {
    int success = 1;
    unsigned int numLines;
    {
        int value = 0;
        success = success && m_reader.readInt(value);
        numLines = value;
    }
    unsigned int numLocals;
    {
        int value = 0;
        success = success && m_reader.readInt(value);
        numLocals = value;
    }
    unsigned int numUpvalues;
    {
        int value = 0;
        success = success && m_reader.readInt(value);
        numUpvalues = value;
    }

    Method::DebugInfo * info = static_cast<Method::DebugInfo *>(getMemoryNoHeader(m_state, Method::relSizeofDebugInfo(numLines, numLocals, numUpvalues), Alloc_IFunction_DebugInfo));
    *debug = info;
    info->localInfo.size = numLocals;
    info->upvalInfo.size = numUpvalues;
    info->lineInfo.size = numLines;
    {
        int value = 0;
        success = success && m_reader.readInt(value);
        info->line_defined = value;
        success = success && m_reader.readInt(value);
        info->last_line_defined = value;
    }
    success = success && m_reader.readString(info->source);
    if (success) {
        if (!info->source) {
            if (parentSource)
                info->source = parentSource;
            else
                info->source = m_state->m_global->m_stringTable.internPinned(m_state, "=?", 2);
        }
        success = success && m_reader.readString(info->name);
    }
    if (success && numLines) {
        Method::fixLineInfoPointer(info);
        success = success && m_reader.readVars(reinterpret_cast<char *>(info->lineInfo.data), info->lineInfo.size * sizeof(unsigned int), sizeof(unsigned int));
    }
    if (success && numLocals) {
        Method::fixLocalInfoPointer(info);
        for (unsigned int i = 0; success && i < info->localInfo.size; ++i) {
            Method::LocalInfo & local = info->localInfo.data[i];
            success = success && m_reader.readString(local.name) && m_reader.readInt(local.start_pc) && m_reader.readInt(local.end_pc);
        }
    }
    if (success && static_cast<int>(numUpvalues) > 0) {
        Method::fixUpvalInfoPointer(info);
        for (unsigned int i = 0; success && i < info->upvalInfo.size; ++i)
            success = success && m_reader.readString(info->upvalInfo.data[i]);
    }
    return success;
}

static rg_state * create_repeat(lua_State *state, char ** memory, rg_state *start, rg_state *last, state_type op, const char *end) {
    rg_state * previous = findPrevious(start, last);
    rg_state * previousRepeat = findRPrevious(start, last);
    rg_state * repeat = rg_new_state(state, memory, op, 0, end);
    previous->out0 = repeat;
    if (previousRepeat)
        previousRepeat->out1 = repeat;
    return repeat;
}

void CodeGenerator::onPrimaryExpressionEnd() {}

void CompilerLexer::readLongString(const int level, const int collect) {
    if (m_reader.hasMore() && isNewline(m_reader.peekNext()))
        skipNewline(m_reader.getNext());
    while (m_reader.hasMore()) {
        switch (m_reader.peekNext()) {
        case '[':
            if (skipStringSeparator(advanceAndSave()) == level) {
                if (level == 0)
                    m_compilerState->signalError("nesting of [[...]] is deprecated", CompilerToken('['));
                advanceAndSave();
            }
            break;
        case ']': {
            unsigned __int64 length = m_currentBuffer.getDataLen();
            if (skipStringSeparator(advanceAndSave()) == level) {
                m_reader.skipNext();
                if (collect)
                    m_currentBuffer.setDataLen(length);
                return;
            }
            break;
        }
        case '\n':
        case '\r': {
            char newline = m_reader.peekNext();
            m_currentBuffer.push('\n');
            m_reader.skipNext();
            skipNewline(newline);
            if (!collect)
                m_currentBuffer.reset();
            break;
        }
        default:
            advanceAndSave();
            break;
        }
    }
    m_compilerState->signalError(collect ? "unfinished long string" : "unfinished long comment", CompilerToken(static_cast<int>(TK_EOS)));
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetLightUserData(const int index, void *value) { SetByType<const int, void *, 0>(index, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void CodeGenerator::onPrefixIdent(InternString *name) { resolveVariable(name, getExpStack().getTop()); }

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetLightUserData(const LuaObject &key, void *value) { SetByType<const LuaObject &, void *, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(ProtoList &list) {
    for (unsigned __int64 i = 0; i < list.m_protoSize; ++i) {
        StructProto * proto = list.m_protoList[i];
        visit_item(proto);
    }
}

HksObject gettable_event_number_outofline_other(lua_State *state, HksObject object, float key, const hksInstruction *pc, unsigned int level) {
    Metatable * metatable = getmetatable_register(state, object);
    if (!metatable)
        metamethodIndexError(state, RegType(object));
    HksObject handler = HKS_METATABLE_GET(state, metatable, M_INDEX);
    if (RegType(handler) == TNIL)
        metamethodIndexError(state, RegType(object));
    return gettable_event_number_outofline_tail(state, object, key, pc, handler, level);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksL_checktable(lua_State *apLua_State, int aiValue) {
    hksi_hksL_checktable(apLua_State, aiValue);
}

void hks_obj_rawset_array(lua_State *state, const HksObject *object, int index, const HksObject *value) {
    if (objectType(object) == TTABLE)
        object->v.table->insertValueIntoArrayPart(state, index, value);
    else
        object->v.tstruct->ensureBackTableForArrayInsert(state, 0, 0, index)->insertInteger(state, index, value);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int base_next(lua_State *state) {
    hksL_checktable(state, 1);
    return vm_intern_next(state);
}

void CodeGenerator::onPrefixSubExpressionStart() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNil(const char *name) { SetByType<const char *, const LPCD::LuaNil &, 0>(name, LPCD::LuaNil()); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void CodeGenerator::onPrefixSubExpressionEnd() {
    transformToRegister(getTopExp());
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNil(const int index) { SetByType<const int, const LPCD::LuaNil &, 0>(index, LPCD::LuaNil()); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int base_pairs(lua_State *state) {
    hksL_checktable(state, 1);
    hksi_lua_pushvalue(state, lua_upvalueindex(1));
    hksi_lua_pushvalue(state, 1);
    hksi_lua_pushnil(state);
    return 3;
}

void BytecodeWriter::dumpMethod(const Method *apMethod, const InternString *apInternString) {
    updateReferencedPrototypes(apMethod);
    dumpInt(apMethod->num_upvals);
    dumpInt(apMethod->num_params);
    dumpChar(apMethod->m_flags & 0xE7);
    dumpInt(apMethod->m_numRegisters);
    dumpInstructions(apMethod);
    dumpConstants(apMethod);
    dumpDebug(apMethod, apInternString);
    dumpChildren(apMethod, apMethod->m_debug ? apMethod->m_debug->source : 0);
}

void GarbageCollector::markTObject(HksObject *object, VisitData_Header *previous, unsigned __int64 depth) {
    switch (objectType(object)) {
    case TSTRING:
        if (markInternString(object->v.str))
            decrementCheckIncrement(m_costs.m_markObject, previous);
        break;
    case TTHREAD:
        markState_extend(object->v.thread, previous, depth);
        break;
    case TTABLE:
        markTable_extend(object->v.table, previous, depth);
        break;
    case TUSERDATA:
        markUserdata_extend(object->v.userData, previous, depth);
        break;
    case TIFUNCTION:
        markClosure_extend(object->v.closure, previous, depth);
        break;
    case TCFUNCTION:
        markCClosure_extend(object->v.cClosure, previous, depth);
        break;
    case TSTRUCT:
        markStruct_extend(object->v.tstruct, previous, depth);
        break;
    }
}

void StructProto::dumpPrototypes(lua_State *state, HashTable *used, BytecodeWriter *writer, int hasPrototypes) {
    writer->dumpInt(1);
    if (hasPrototypes) {
        HashTable * dumped = HashTable::Create(state, 0, used->getHashSize());
        HksObject key;
        {
            HksObject table;
            key.v.boolean = 1;
            table.v.table = dumped;
            key.t = TBOOLEAN;
            table.t = TTABLE;
            used->tableInsert(state, &key, &table);
        }
        key.t = TNIL;
        for (;;) {
            HksObject value = used->getNext(&key);
            if (objectType(&value) == TNIL)
                break;
            if (objectType(&key) == TLIGHTUSERDATA)
                dumpPrototype(state, dumped, writer, StructUtil::findProto(state, static_cast<unsigned short>(reinterpret_cast<unsigned __int64>(key.v.ptr))));
        }
    }
    writer->dumpString(0);
}

void Visitor::visit_children(Method::Array<InternString *> &names) {
    for (unsigned int i = 0; i < names.size; ++i)
        visit_item(names.data[i]);
}

void CodeGenerator::onFieldSeparator() {
    fixExpressionToAnyRegister(getTopExp());
    getExpStack().increment();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNil(const LuaObject &key) { SetByType<const LuaObject &, const LPCD::LuaNil &, 0>(key, LPCD::LuaNil()); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(Method::Array<Method::LocalInfo> &arArray) {
    for (unsigned int i = 0; i < arArray.size; ++i) {
        Method::LocalInfo *pData = arArray.data;
        target(pData[i]);
        pre(pData[i]);
        visit_children(pData[i]);
        post(pData[i]);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace {

inline char SafePattern::operator*() {
    if (m_patternCurrent <= m_patternEnd)
        return *m_patternCurrent;
    return 0;
}

}}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks {

void CodeGenerator::onField(InternString *name) {
    ExpDescription & key = getExpStack().pop();
    initConstantString(key, name);
    indexExpression(getTopExp(), key);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNumber(const char *name, const float value) { SetByType<const char *, const float, 0>(name, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

HksObject gettable_event_number_outofline_tail(lua_State *state, HksObject object, float key, const hksInstruction *pc, HksObject handler, unsigned int level) {
    if (RegType(handler) == TCFUNCTION || RegType(handler) == TIFUNCTION) {
        hksi_lua_checkstack(state, 3);
        S_API_STACK_PUSH_KR(state, handler, object, MakeNumber(key));
        vm_call(state, 2, 1, pc);
        return S_API_STACK_POP(state);
    }
    if (level == 0)
        hksi_luaL_error(state, "loop in gettable");
    return gettable_event_number(state, handler, key, pc, level - 1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNumber(const int index, const float value) { SetByType<const int, const float, 0>(index, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int BytecodeWriter::dumpFunction(const Method *apMethod) {
    dumpHeader();
    dumpMethod(apMethod, 0);
    if (m_seenPrototypes != 0 && apMethod->num_upvals > 0)
        hksi_luaL_error(m_state,
            "Attempt to dump a function that uses structures, and references upvalues outside its scope is not supported.");
    StructProto::dumpPrototypes(m_state, m_prototypesTable, this, m_seenPrototypes);
    return m_status;
}

void CodeGenerator::onSelfCall(InternString *name) {
    ExpDescription key;
    initConstantString(key, name);
    applySelf(getTopExp(), key);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNumber(const LuaObject &key, const float value) { SetByType<const LuaObject &, const float, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(Method::LocalInfo &arLocalInfo) {
    visit_item(arLocalInfo.name);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_next(lua_State *, const HksObject *object, HksObject *key, HksObject *value) {
    if (objectType(object) == TTABLE) {
        HksObject found = object->v.table->getNext(key);
        *value = found;
    } else {
        HksObject found = object->v.tstruct->getNext(key);
        *value = found;
    }
    if (objectType(value) == TNIL)
        key->t = TNIL;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks { namespace {

inline bool SafePattern::nextCharIs(char character) {
    if (m_patternCurrent < m_patternEnd)
        return m_patternCurrent[1] == character;
    return false;
}

}}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks {

static int base_ipairs(lua_State *state) {
    hksL_checktable(state, 1);
    hksi_lua_pushvalue(state, lua_upvalueindex(1));
    hksi_lua_pushvalue(state, 1);
    hksi_lua_pushinteger(state, 0);
    return 3;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetObject(const char *name, const LuaObject &value) { SetByType<const char *, const LuaObject &, 0>(name, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

unsigned int Parser::parseExpressionList() {
    unsigned int count = 1;
    parseExpression();
    for (CompilerLexer * lexer = m_lexer; lexer->getCurrentToken() == ','; lexer = m_lexer) {
        lexer->readToken();
        m_acceptor->onExpressionListNext();
        parseExpression();
        ++count;
    }
    return count;
}

void CodeGenerator::onExpressionNumber(const float value) { new (&getExpStack().getTop()) ExpDescription(value); }

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetObject(const int index, const LuaObject &value) { SetByType<const int, const LuaObject &, 0>(index, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void hksi_prepareLError(lua_State *state, const char *format, const char *extraMessage, char *args) {
    int count = 4;
    hksi_luaL_where(state, 0);
    hksi_lua_pushvfstring(state, format, args);
    if (extraMessage) {
        hksi_lua_pushstring(state, extraMessage);
        count = 5;
    }
    hksi_lua_pushlstring(state, "\n", 1);
    hksi_hks_traceback(state, state, 0, 10);
    hksi_lua_concat(state, count);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int lua_getinfo_cfunction(lua_State *state, cclosure *function, lua_Debug *record, const char *what) {
    int pushLines = 0;
    int pushFunction = 0;
    for (; *what; ++what) {
        switch (*what) {
        case 'n':
            getFunctionName(state, record);
            if (function->m_name)
                record->name = function->m_name->getData();
            if (!record->name)
                record->name = "(anonymous)";
            break;
        case 'S':
            record->source = "=[C]";
            record->what = "C";
            record->linedefined = record->lastlinedefined = -1;
            hkss_stringCopy(record->short_src, sizeof(record->short_src), "[C]");
            break;
        case 'l':
            record->currentline = -1;
            break;
        case 'u':
            record->nparams = 0;
            record->nups = function->m_numUpvalues;
            record->ishksfunc = isHksClosure(function);
            break;
        case 'f':
            pushFunction = 1;
            break;
        case 'L':
            pushLines = 1;
            break;
        default:
            return 0;
        }
    }
    if (pushFunction)
        S_API_STACK_PUSH(state, MakePointer(function, TCFUNCTION));
    if (pushLines)
        hksi_lua_pushnil(state);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetObject(const LuaObject &key, const LuaObject &value) { SetByType<const LuaObject &, const LuaObject &, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void CodeGenerator::onExpressionString(InternString *string) { new (&getExpStack().getTop()) ExpDescription(VK, static_cast<int>(resolveConstant(string)), TSTRING, 0); }

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace {

inline void SafePattern::operator++() { ++m_patternCurrent; }

}}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks {

static int base_type(lua_State *state) {
    int type = objectType(state->m_apistack.base);
    if (type == LUA_TNONE)
        luaL_argerror(state, 1, "value expected");
    S_API_STACK_PUSH(state, state->m_global->m_staticStringCache.getStringObject(STATIC_STRING_START_TYPE + type));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetString(const char *name, const char * const value) { SetByType<const char *, const char *, 0>(name, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

static const luaL_Reg osFunctions[] = {
    {"clock", os_clock},
    {"exit", os_exit},
    {"remove", os_remove},
    {"rename", os_rename},
    {"date", os_date},
    {"time", os_time},
    {"difftime", os_difftime},
    {"setlocale", os_setlocale},
    {"rawclock", os_rawclock},
    {"clockpersecond", os_clockpersecond},
    {"tmpname", os_tmpname},
    {"sleep", os_sleep},
    {"execute", os_execute},
    {"getenv", os_getenv},
    {0, 0},
};

int luaopen_os(lua_State * state) {
    hksL_register(state, "os", osFunctions, 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onExpressionIntLiteral(const unsigned __int64 value, const int token) {
    HksObject literal = NilValue;
    if (token == CompilerTokens::TK_64BIT_LITERAL) {
        checkCondition(m_settings.getIntLiteralsEnabled() & HksCompilerSettings::INT_LITERALS_LUD, "int literals not enabled in compiler options");
        literal.v.ptr = reinterpret_cast<void *>(value);
        literal.t = TLIGHTUSERDATA;
    } else if (token == CompilerTokens::TK_60BIT_LITERAL) {
        checkCondition(m_settings.getIntLiteralsEnabled() & HksCompilerSettings::INT_LITERALS_UI64, "int literals not enabled in compiler options");
        signalError("60-bit literal not supported without HKS_UI64API");
    }
    new (&getExpStack().getTop()) ExpDescription(VK, static_cast<int>(resolveConstant(&literal)), objectType(&literal), 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace {

inline bool SafePattern::isFinished() const { return m_patternCurrent >= m_patternEnd; }

}}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetString(const int index, const char * const value) { SetByType<const int, const char *, 0>(index, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Parser::parseFunction(unsigned int auiValue) {
    m_acceptor->onFunctionStart();
    m_lexer->readToken();
    int iParseFunctionName = parseFunctionName();
    m_acceptor->onFunctionNameParsed();
    parseFunctionBody(iParseFunctionName, auiValue);
    m_acceptor->onFunctionEnd(auiValue);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetString(const LuaObject &key, const char * const value) { SetByType<const LuaObject &, const char *, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int io_input(lua_State *state) {
    return io_input_or_output(state, 1, "r");
}

void prepareLError(lua_State *apLua_State, const char *apString, const char *apString2, char *apString3) {
    hksi_prepareLError(apLua_State, apString, apString2, apString3);
}

HashTable *BytecodeWriter::getGcTable() const {
    return m_prototypesTable;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::Lookup(const char *path) const {
    lua_State * state = GetCState();
    SimplePush();

    const char * end;
    do {
        end = strchr(path, '.');
        if (!end)
            end = path + strlen(path);
        lua_pushlstring(state, path, end - path);
        if (lua_isnumber(state, -1)) {
            lua_pushnumber(state, lua_tonumber(state, -1));
            lua_replace(state, -2);
        }
        lua_rawget(state, -2);
        if (!lua_istable(state, -1)) {
            lua_remove(state, -2);
            break;
        }
        lua_remove(state, -2);
        path = end + 1;
    } while (*end == '.');

    LuaObject result(m_state, -1);
    lua_pop(state, 1);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int io_output(lua_State *state) {
    return io_input_or_output(state, 2, "w");
}

BytecodeWriter *BytecodeWriter::getGcPrev() const {
    return m_gcPrev;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_luaL_error(lua_State *state, const char *format, ...) {
    va_list args;
    va_start(args, format);
    hksi_prepareLError(state, format, 0, args);
    va_end(args);
    return hksi_hks_error(state, LUA_ERRRUN);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Serializer::persist() {
    hksi_lua_createtable(m_state, 0, 8);
    hksi_lua_insert(m_state, 2);
    Header header;
    header.m_tag[0] = 'K';
    header.m_tag[1] = 'O';
    header.m_tag[2] = 'R';
    header.m_tag[3] = 'E';
    header.m_version = 4;
    write(&header, sizeof(header));
    persistTop();
}

void CodeGenerator::checkConstructorSlotAssign(const StructProto *proto, InternString *name) {
    if (m_settings.isEmitStruct() && proto && !proto->findSlot(name) && !proto->hasBacking())
        signalError("Attempt to assign slot '%s' on instances of '%s is not allowed.", name, proto->getName());
}

void Parser::parseLocalFunction() {
    m_lexer->readToken();
    checkCurrentToken(0x400022);
    m_acceptor->onLocalFunctionStart();
    m_acceptor->onLocalFunctionName(m_lexer->getCurrentToken().getStr());
    m_lexer->readToken();
    parseFunctionBody(0, m_lexer->getLineNumber());
    m_acceptor->onLocalFunctionEnd();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

unsigned __int64 hks_obj_objlen(lua_State *, const HksObject *object) {
    switch (objectType(object)) {
    case TNUMBER: {
        char buffer[256];
        return hkss_stringPrint(buffer, sizeof(buffer), "%0.8g", object->v.number);
    }
    case TSTRING:
        return static_cast<int>(object->v.str->getLength());
    case TTABLE:
        return object->v.table->contiguousArraySize();
    case TUSERDATA:
        return object->v.userData->getPayloadSize();
    case TSTRUCT: {
        HashTable * table = object->v.tstruct->getBackTable();
        return table ? table->contiguousArraySize() : 0;
    }
    default:
        return 0;
    }
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int base_istable(lua_State *state) {
    luaL_checkany(state, 1);
    int type = hksi_lua_type(state, 1);
    hksi_lua_pop(state, 1);
    if (type == LUA_TTABLE || type == LUA_TSTRUCT)
        hksi_lua_pushboolean(state, 1);
    else
        hksi_lua_pushboolean(state, 0);
    return 1;
}

unsigned int HashTable::contiguousArraySize() const {
    if (m_arraySize != 0 && RegType(m_arrayPart[m_arraySize - 1]) == TNIL) {
        unsigned int upper = m_arraySize;
        unsigned int lower = 0;
        while (upper - lower > 1) {
            unsigned int middle = (lower + upper) / 2;
            if (RegType(m_arrayPart[middle - 1]) == TNIL)
                upper = middle;
            else
                lower = middle;
        }
        return lower;
    }

    if (getHashSize() < 1)
        return m_arraySize;

    unsigned int lower = m_arraySize;
    unsigned int upper = m_arraySize + 1;
    const Node * node = findKeyIntegerPosition(upper);
    while (node && RegType(node->m_value) != TNIL) {
        lower = upper;
        upper *= 2;
        if (upper > 0x7fffffff) {
            unsigned int i = 1;
            for (; i <= m_arraySize; ++i) {
                if (RegType(m_arrayPart[i - 1]) == TNIL)
                    return i - 1;
            }
            while (findKeyIntegerPosition(i))
                ++i;
            return i - 1;
        }
        node = findKeyIntegerPosition(upper);
    }
    while (upper - lower > 1) {
        unsigned int middle = (upper + lower) / 2;
        node = findKeyIntegerPosition(middle);
        if (node && RegType(node->m_value) != TNIL)
            lower = middle;
        else
            upper = middle;
    }
    return lower;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_State *hks_newstate(const HksStateSettings &arHksStateSettings) {
    return hksi_hks_newstate(arHksStateSettings);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static const unsigned int allCharacters[8] = {0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff};
static const unsigned int letters[8] = {0x00000000, 0x00000000, 0x07fffffe, 0x07fffffe, 0xd4005408, 0x04200400, 0xff7fffff, 0xff7fffff};
static const unsigned int control[8] = {0xffffffff, 0x00000000, 0x00000000, 0x80000000, 0x2001a002, 0x00002000, 0x00000000, 0x00000000};
static const unsigned int digits[8] = {0x00000000, 0x03ff0000, 0x00000000, 0x00000000, 0x00000000, 0x020c0000, 0x00000000, 0x00000000};
static const unsigned int lowercaseLetters[8] = {0x00000000, 0x00000000, 0x00000000, 0x07fffffe, 0x54000008, 0x04200400, 0x80000000, 0xff7fffff};
static const unsigned int punctuation[8] = {0x00000000, 0xfc00fffe, 0xf8000001, 0x78000001, 0x08fe0af4, 0xfffffffe, 0x00800000, 0x00800000};
static const unsigned int space[8] = {0x00003e00, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00000000, 0x00000000};
static const unsigned int uppercaseLetters[8] = {0x00000000, 0x00000000, 0x07fffffe, 0x00000000, 0x80005400, 0x00000000, 0x7f7fffff, 0x00000000};
static const unsigned int alphanumeric[8] = {0x00000000, 0x03ff0000, 0x07fffffe, 0x07fffffe, 0xd4005408, 0x062c0400, 0xff7fffff, 0xff7fffff};
static const unsigned int hexadecimal[8] = {0x00000000, 0x03ff0000, 0x0000007e, 0x0000007e, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
static const unsigned int zero[8] = {0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
static const unsigned int notLetters[8] = {0xffffffff, 0xffffffff, 0xf8000001, 0xf8000001, 0x2bffabf7, 0xfbdffbff, 0x00800000, 0x00800000};
static const unsigned int notControl[8] = {0x00000000, 0xffffffff, 0xffffffff, 0x7fffffff, 0xdffe5ffd, 0xffffdfff, 0xffffffff, 0xffffffff};
static const unsigned int notDigits[8] = {0xffffffff, 0xfc00ffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xfdf3ffff, 0xffffffff, 0xffffffff};
static const unsigned int notLowercaseLetters[8] = {0xffffffff, 0xffffffff, 0xffffffff, 0xf8000001, 0xabfffff7, 0xfbdffbff, 0x7fffffff, 0x00800000};
static const unsigned int notPunctuation[8] = {0xffffffff, 0x03ff0001, 0x07fffffe, 0x87fffffe, 0xf701f50b, 0x00000001, 0xff7fffff, 0xff7fffff};
static const unsigned int notSpace[8] = {0xffffc1ff, 0xfffffffe, 0xffffffff, 0xffffffff, 0xffffffff, 0xfffffffe, 0xffffffff, 0xffffffff};
static const unsigned int notUppercaseLetters[8] = {0xffffffff, 0xffffffff, 0xf8000001, 0xffffffff, 0x7fffabff, 0xffffffff, 0x80800000, 0xffffffff};
static const unsigned int notAlphanumeric[8] = {0xffffffff, 0xfc00ffff, 0xf8000001, 0xf8000001, 0x2bffabf7, 0xf9d3fbff, 0x00800000, 0x00800000};
static const unsigned int notHexadecimal[8] = {0xffffffff, 0xfc00ffff, 0xffffff81, 0xffffff81, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff};
static const unsigned int notZero[8] = {0xfffffffe, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff};
static const unsigned int * const predefinedSets[] = {
    letters, control, digits, lowercaseLetters, punctuation, space, uppercaseLetters, alphanumeric, hexadecimal, zero,
    notLetters, notControl, notDigits, notLowercaseLetters, notPunctuation, notSpace, notUppercaseLetters, notAlphanumeric, notHexadecimal, notZero,
};

// Translates a pattern of Lua into states that follow one another. The memory is the caller's buffer if it is large enough.
rg_state * parse_pattern(lua_State * state, const char * pattern, unsigned __int64 length, int plain, char * buffer) {
    rg_state * captures[10];
    rg_state ** links[2];
    links[1] = 0;
    int numCaptures = 0;
    int numOpen = 0;
    SafePattern current(pattern, length);
    unsigned __int64 size = length * sizeof(rg_state) + 168;
    char * memory = buffer;
    if (!memory || size > 2088)
        memory = static_cast<char *>(lua_newuserdata(state, size));
    const char * memoryEnd = memory + size;
    buffer = memory;
    rg_state * start = rg_new_state(state, &buffer, START, 0, memoryEnd);
    if (!plain && *current == '^') {
        start->value = 1;
        ++current;
    }
    rg_state * last = start;
    links[0] = &start->out0;
    unsigned __int64 depth = 0;
    int repeatable = 0;
    while (!current.isFinished()) {
        unsigned char character = plain ? 'x' : *current;
        switch (character) {
        case '%': {
            ++current;
            if (current.isFinished())
                return 0;
            if (isdigit(*current)) {
                int capture = *current - '0';
                if (!check_capture(start, capture))
                    return 0;
                last = rg_new_state(state, &buffer, CAPTURE, capture, memoryEnd);
            } else {
                int set = parse_predefined_character_set(*current);
                if (set > ALL) {
                    last = rg_new_state(state, &buffer, RANGE, 0, memoryEnd);
                    last->r = const_cast<unsigned int *>(predefinedSets[set - LETTERS]);
                } else if (set == 'b') {
                    if (current.oneCharLeft())
                        return 0;
                    ++current;
                    last = rg_new_state(state, &buffer, BALANCE, 0, memoryEnd);
                    last->r = static_cast<unsigned int *>(GET_MEMORY(state, &buffer, 2 * sizeof(unsigned int)));
                    last->r[0] = *current;
                    ++current;
                    last->r[1] = *current;
                } else {
                    goto literal;
                }
            }
            patchout_handling(links, last, &last->out0, 0);
            ++current;
            repeatable = 1;
            break;
        }
        case '(':
            last = rg_new_state(state, &buffer, CAPTURE_START, ++numCaptures, memoryEnd);
            patchout_handling(links, last, &last->out0, 0);
            if (current.nextCharIs(')')) {
                ++current;
                ++current;
            } else {
                ++numOpen;
                captures[depth++] = last;
                ++current;
            }
            repeatable = 0;
            break;
        case ')':
            if (!depth)
                return 0;
            --numOpen;
            last = rg_new_state(state, &buffer, CAPTURE_END, captures[--depth]->value, memoryEnd);
            patchout_handling(links, last, &last->out0, 0);
            ++current;
            repeatable = 0;
            break;
        case '.':
            last = rg_new_state(state, &buffer, ALL, 0, memoryEnd);
            patchout_handling(links, last, &last->out0, 0);
            ++current;
            repeatable = 1;
            break;
        case '[': {
            int first = -1;
            int range = 0;
            last = rg_new_state(state, &buffer, RANGE, 0, memoryEnd);
            patchout_handling(links, last, &last->out0, 0);
            unsigned int * bitmap = static_cast<unsigned int *>(GET_MEMORY(state, &buffer, 8 * sizeof(unsigned int)));
            last->r = bitmap;
            bitmap_clear(bitmap);
            ++current;
            if (*current == '^') {
                last->value = 1;
                ++current;
            }
            do {
                switch (*current) {
                case '-':
                    if (first != -1) {
                        range = 1;
                        break;
                    }
                    goto member;
                case '%': {
                    ++current;
                    if (current.isFinished())
                        return 0;
                    int set = parse_predefined_character_set(*current);
                    ++current;
                    if (set < ALL) {
                        if (range == 1) {
                            bitmap_set_range(bitmap, first, set);
                            range = 0;
                            first = -1;
                        } else if (*current == '-') {
                            first = set;
                        } else {
                            bitmap_set(bitmap, set);
                        }
                    } else {
                        if (range == 1)
                            return 0;
                        if (set == ALL)
                            bitmap_union(bitmap, allCharacters);
                        else
                            bitmap_union(bitmap, predefinedSets[set - LETTERS]);
                    }
                    continue;
                }
                default:
                member:
                    if (range == 1) {
                        bitmap_set_range(bitmap, first, *current);
                        range = 0;
                        first = -1;
                    } else if (current.nextCharIs('-')) {
                        first = *current;
                    } else {
                        bitmap_set(bitmap, *current);
                    }
                    break;
                }
                ++current;
            } while (!current.isFinished() && *current != ']');
            if (range == 1) {
                bitmap_set(bitmap, first);
                bitmap_set(bitmap, '-');
            }
            if (current.isFinished())
                return 0;
            if (last->value)
                bitmap_negate(bitmap, bitmap);
            ++current;
            repeatable = 1;
            break;
        }
        case '*':
        case '-': {
            if (!repeatable)
                goto literal;
            rg_state * repeat = create_repeat(state, &buffer, start, last, character == '*' ? STAR : MINUS, memoryEnd);
            links[0] = &repeat->out0;
            links[1] = 0;
            repeat->out1 = last;
            last->out0 = repeat;
            last = repeat;
            ++current;
            repeatable = 0;
            break;
        }
        case '+': {
            if (!repeatable)
                goto literal;
            rg_state * repeat = rg_new_state(state, &buffer, PLUS, 0, memoryEnd);
            repeat->out1 = last;
            patchout_handling(links, repeat, &repeat->out0, 0);
            last = repeat;
            ++current;
            repeatable = 0;
            break;
        }
        case '?': {
            if (!repeatable)
                goto literal;
            rg_state * repeat = create_repeat(state, &buffer, start, last, QMARK, memoryEnd);
            links[0] = &last->out0;
            links[1] = &repeat->out1;
            repeat->out0 = last;
            last = repeat;
            ++current;
            repeatable = 0;
            break;
        }
        case '$':
            if (current.oneCharLeft()) {
                start->value |= 2;
                ++current;
                repeatable = 0;
                break;
            }
        default:
        literal:
            last = rg_new_state(state, &buffer, static_cast<state_type>(current), 0, memoryEnd);
            patchout_handling(links, last, &last->out0, 0);
            ++current;
            repeatable = 1;
            break;
        }
    }
    if (numOpen)
        return 0;
    patchout_handling(links, rg_new_state(state, &buffer, MATCH, 0, memoryEnd), 0, 0);
    start->num_captures = numCaptures;
    return start;
}

inline void GarbageCollector::markState_resume(ResumeData_Entry *entry, unsigned __int64 depth) {
    lua_State * state = entry->State.m_state;
    VisitData_State visitData;
    visitData.h2.m_prev = 0;
    visitData.m_data = entry->State;
    markState_common(state, &visitData, depth);
}

void CodeGenerator::onExpressionNil() { new (&getExpStack().getTop()) ExpDescription(VNIL); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_error(lua_State *state, const char *format, ...) {
    va_list args;
    va_start(args, format);
    prepareLError(state, format, 0, args);
    va_end(args);
    return lua_error(state);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// True if the type is not known here, so that an instruction has to check it.
int CodeGenerator::checkTypedAssign(HksObjectType type, const StructProto *proto, const ExpDescription &value) {
    char message[1024];
    if (type == TNIL)
        return 0;
    if (value.m_inferredType == TNONE)
        return 1;
    if (value.m_inferredType == TNIL)
        return 0;
    if (value.m_inferredType == type && (type != TSTRUCT || value.m_inferredProto == proto))
        return 0;
    hkss_stringPrint(message, sizeof(message), "Attempting to set local variable of type '%s%s' to type '%s%s'", type == TSTRUCT ? "struct " : s_compilerTypeName[type + 2],
                     type == TSTRUCT ? proto->getName()->getData() : "", value.m_inferredType == TSTRUCT ? "struct " : s_compilerTypeName[value.m_inferredType + 2],
                     value.m_inferredType == TSTRUCT ? value.m_inferredProto->getName()->getData() : "");
    signalError(message);
    return 0;
}

void Parser::parseLocalDefinition() {
    m_acceptor->onLocalDefStart();
    do {
        if (m_lexer->getCurrentToken() != TK_NAME)
            signalTokenExpectedError(TK_NAME);
        InternString * name = m_lexer->getCurrentToken().getStr();
        if (m_lexer->peekNextToken() == ':') {
            m_lexer->readToken();
            m_lexer->readToken();
            checkCurrentToken(TK_NAME);
            m_acceptor->onLocalDefinedTyped(name, m_lexer->getCurrentToken().getStr());
        } else {
            m_acceptor->onLocalDefined(name);
        }
        m_lexer->readToken();
    } while (testNext(m_lexer, ','));
    if (testNext(m_lexer, '=')) {
        m_acceptor->onLocalDefAssignmentStart();
        const unsigned int count = parseExpressionList();
        m_acceptor->onLocalDefAssignmentEnd(count);
    } else {
        m_acceptor->onLocalDefNoAssignment();
    }
    m_acceptor->onLocalDefEnd();
}

void CodeGenerator::onExpressionTrue() { new (&getExpStack().getTop()) ExpDescription(VTRUE); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_State * hksi_lua_newthread(lua_State *state) {
    lua_State * thread = static_cast<lua_State *>(getMemory(state, sizeof(lua_State), Alloc_State));
    memset(&thread->m_global, 0, sizeof(lua_State) - sizeof(ChunkHeader));
    thread->m_name = const_cast<InternString *>(&StaticStringCache::s_strings[STATIC_STRING_TYPE_THREAD]);
    thread->globals = state->globals;
    thread->m_global = state->m_global;
    thread->m_debugHook.m_callback = state->m_debugHook.m_callback;
    thread->m_debugHook.m_mask = state->m_debugHook.m_mask;
    thread->m_debugHook.m_counter = state->m_debugHook.m_counter;
    thread->m_status = lua_State::NEW;
    thread->m_next = state->m_global->m_root->m_next;
    state->m_global->m_root->m_next = thread;
    S_API_STACK_PUSH(state, MakePointer(thread, TTHREAD));
    init_state_common(state, thread);
    return thread;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

CompilerToken CompilerLexer::readBOM() {
    switch (m_reader.getNext()) {
    case '\0':
        if (m_reader.getNext() == '\0' && m_reader.getNext() == '\xfe' && m_reader.getNext() == '\xff')
            return CompilerToken(static_cast<int>(TK_BOM_UTF32BE));
        break;
    case '\xff':
        if (m_reader.getNext() == '\xfe')
            return CompilerToken(static_cast<int>(TK_BOM_UTF16LE));
        break;
    case '\xfe':
        if (m_reader.getNext() == '\xff') {
            if (m_reader.peekNext() != '\0')
                return CompilerToken(static_cast<int>(TK_BOM_UTF16BE));
            m_reader.getNext();
            if (m_reader.peekNext() == '\0')
                return CompilerToken(static_cast<int>(TK_BOM_UTF32LE));
        }
        break;
    case '\xef':
        if (m_reader.getNext() == '\xbb' && m_reader.getNext() == '\xbf')
            return CompilerToken(static_cast<int>(TK_BOM_UTF8));
        break;
    }
    return CompilerToken(static_cast<int>(TK_BOM_INVALID));
}

Method *Preprocessor::getCompiledFunction() {
    return m_nextAcceptor->getCompiledFunction();
}

void CodeGenerator::onExpressionFalse() { new (&getExpStack().getTop()) ExpDescription(VFALSE); }

void Serializer::read(void *destination, const unsigned __int64 size) {
    unsigned __int64 position = m_bufferPos;
    if (position + size <= m_bufferSize) {
        m_bufferPos = position + size;
        memcpy(destination, m_buffer + position, size);
        return;
    }
    unsigned __int64 done = 0;
    do {
        if (m_bufferPos == m_bufferSize)
            renewReadBuffer();
        unsigned __int64 available = m_bufferSize - m_bufferPos;
        if (size < available)
            available = size;
        done += available;
        memcpy(destination, m_buffer + m_bufferPos, done);
        m_bufferPos += done;
        destination = static_cast<char *>(destination) + done;
    } while (done < size);
}

static int base_unpack(lua_State *state) {
    hksL_checktable(state, 1);
    int first = luaL_optinteger(state, 2, 1);
    int last = luaL_optinteger(state, 3, static_cast<int>(hksi_lua_objlen(state, 1)));
    if (first > last)
        return 0;
    int count = last - first + 1;
    if (count <= 0 || !hksi_lua_checkstack(state, count))
        return luaL_error(state, "too many results to unpack");
    for (; first <= last; ++first)
        hksi_lua_rawgeti(state, 1, first);
    return count;
}

void GarbageCollector::markState_extend(lua_State *state, VisitData_Header *previous, unsigned __int64 depth) {
    if (state->isBlack())
        return;
    state->setBlack();

    VisitData_State visitData;
    visitData.h2.m_prev = previous;
    visitData.m_data.h.m_type = TTHREAD;
    visitData.m_data.m_state = state;
    visitData.m_data.m_phase = GC_STATE_MARKING_UPVALUES;
    visitData.m_data.m_pending = state->pending;
    m_stepsLeft -= m_costs.m_markObject;
    if (state->m_name) {
        markInternString(state->m_name);
        m_stepsLeft -= m_costs.m_markObject;
    }

    state->m_nextStateStack = 0;
    if (m_startOfStateStackList)
        m_endOfStateStackList->m_nextStateStack = state;
    else
        m_startOfStateStackList = state;
    m_endOfStateStackList = state;

    checkIncrement(&visitData.h2);
    checkDepth(depth, &visitData.h2);
    markState_common(state, &visitData, depth);
}

void CodeGenerator::onExpressionDots() {
    checkCondition(getTopFun().m_flags, "cannot use '...' outside a vararg function");
    new (&getExpStack().getTop()) ExpDescription(VVARARG, appendCodeABC(HKS_OPCODE_VARARG, 0, 1, 0));
    getTopFun().m_flags &= ~VARARG_NEEDSARG;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_luaL_getmetafield(lua_State *state, int index, const char *event) {
    if (!hksi_lua_getmetatable(state, index))
        return 0;
    hksi_lua_pushstring(state, event);
    hksi_lua_rawget(state, -2);
    if (hksi_lua_isnil(state, -1)) {
        hksi_lua_pop(state, 2);
        return 0;
    }
    hksi_lua_remove(state, -2);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int io_tmpfile(lua_State *state) {
    void * userData;
    lua_Alloc allocator = lua_getallocf(state, &userData);
    HksFile * file = hksf_tmpfile(allocator, userData);
    if (!file) {
        hksi_lua_pushnil(state);
        pushstrerror(state, 0);
        return 3;
    }
    createFileHandle(state, file, TMPFILE);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

unsigned __int64 hks_obj_rawlength(lua_State *, const HksObject *object) {
    int type = objectType(object);
    if (type == TTABLE)
        return object->v.table->getArraySize();
    if (type == TSTRUCT) {
        HashTable * table = object->v.tstruct->getBackTable();
        return table ? table->contiguousArraySize() : 0;
    }
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onSingleExpressionStart() {
    getExpStack().increment();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::RegisterHelper(const char *name, lua_CFunction function, int numUpvalues, const void *callee, unsigned int calleeSize, void *data, unsigned int dataSize) {
    lua_State * state = GetCState();
    SimplePush();

    if (dataSize) {
        unsigned char * buffer = static_cast<unsigned char *>(lua_newuserdata(state, calleeSize + dataSize));
        unsigned int position = 0;
        if (calleeSize) {
            memcpy(buffer, callee, calleeSize);
            position = calleeSize;
        }
        memcpy(buffer + position, data, dataSize);
        ++numUpvalues;
    }

    if (numUpvalues > 0)
        lua_insert(state, -numUpvalues);
    hks_pushnamedcclosure(state, function, numUpvalues, "function", 0);
    lua_setfield(state, -2, name);
    lua_pop(state, 1);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void CodeGenerator::onSingleExpressionEnd() {
    fixExpressionToNextRegister(getExpStack().getTop());
    getExpStack().decrement();
}

static int io_open(lua_State *state) {
    const char * fileName = luaL_checklstring(state, 1, 0);
    const char * mode = luaL_optlstring(state, 2, "r", 0);
    void * userData;
    lua_Alloc allocator = lua_getallocf(state, &userData);
    HksFile * file = hksf_fopen(fileName, mode, allocator, userData);
    if (!file) {
        hksi_lua_pushnil(state);
        pushstrerror(state, fileName);
        return 3;
    }
    createFileHandle(state, file, REGULAR);
    return 1;
}

void CodeGenerator::onExpressionListNext() {
    fixExpressionToNextRegister(getTopExp());
    emitExpressionListEntryTyping(getTopExp());
    if (getTopExp().m_inferredType != TNONE) {
        if (getTopExp().m_inferredType == TSTRUCT)
            getTopFun().m_expListStack.getTop().m_listTyping.push(FunctionGenerationState::TypeInfo(getTopExp().m_inferredProto));
        else
            getTopFun().m_expListStack.getTop().m_listTyping.push(FunctionGenerationState::TypeInfo(getTopExp().m_inferredType));
    } else {
        getTopFun().m_expListStack.getTop().m_listTyping.push(FunctionGenerationState::TypeInfo());
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_getmetafield(lua_State *apLua_State, int aiValue, const char *apString) {
    return hksi_luaL_getmetafield(apLua_State, aiValue, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int base_assert(lua_State *state) {
    luaL_checkany(state, 1);
    int condition = hksi_lua_toboolean(state, 1);
    const char * message = luaL_optlstring(state, 2, "assertion failed", 0);
    if (!condition && !hks_debugbreakpoint(state, message))
        return luaL_error(state, message);
    return hksi_lua_gettop(state);
}

CodeGenerator::StructAssignmentType CodeGenerator::checkSlotAssign(InternString *name, const ExpDescription &value, StructResolutionChain &chain) {
    if (!chain.m_isConsistentTypes)
        return STRUCT_ASSIGN_GEN;
    const StructProto * proto = 0;
    HksObjectType type = TNONE;
    switch (value.m_kind) {
    case VNIL:
        return STRUCT_ASSIGN_NIL;
    case VTRUE:
    case VFALSE:
        type = TBOOLEAN;
        break;
    case VK: {
        const HksObject constant = getTopFun().m_constants[value.getInfo()];
        type = objectType(&constant);
        if (type == TSTRUCT)
            proto = constant.v.tstruct->getProto();
        break;
    }
    case VKNUM:
        type = TNUMBER;
        break;
    default:
        type = value.m_inferredType;
        proto = value.m_inferredProto;
        break;
    }
    if (type == TNIL)
        return STRUCT_ASSIGN_NIL;
    if (chain.m_resultType == TNONE)
        return STRUCT_ASSIGN_NOTP;
    if (type == TNONE)
        return STRUCT_ASSIGN_GEN;
    if (chain.m_resultType != type)
        signalError("Attempt to assign a value of invalid type to slot '%s' (expected '%s').", name, chain.m_resultType);
    if (proto != chain.m_resultProto)
        signalError("Attempt to assign an instance of '%s' to slot '%s' (expected '%s').", proto->getName(), name, chain.m_resultProto->getName());
    return STRUCT_ASSIGN_NOTP;
}

inline int Serializer::readInt() {
    unsigned __int64 position = m_bufferPos;
    if (position + sizeof(int) <= m_bufferSize) {
        m_bufferPos = position + sizeof(int);
        return *reinterpret_cast<const int *>(m_buffer + position);
    }
    int value;
    read(&value, sizeof(value));
    return value;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_State *lua_newthread(lua_State *apLua_State) {
    return hksi_lua_newthread(apLua_State);
}

void luaL_getmetatable(lua_State *state, const char *name) { hksi_lua_getfield(state, LUA_REGISTRYINDEX, name); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// "@name" is the name of a file, "=name" is taken as it is, and anything else is the source itself: then its first line is shown.
void fillInShortSource(char *out, unsigned __int64 size, const char *source) {
    if (!source) {
        hkss_stringPrint(out, size, "%s?%s", "[string \"", "\"]");
        return;
    }
    if (source[0] == '@') {
        unsigned __int64 length = strlen(source);
        if (length > size - 7) {
            hkss_stringCopy(out, 4, "...");
            hkss_stringCopy(out + 3, size - 3, source + 8 + (length - size));
        } else {
            hkss_stringCopy(out, size, source + 1);
        }
    } else if (source[0] == '=') {
        unsigned __int64 length = strlen(source);
        if (length > size)
            length = size;
        hkss_stringCopy(out, length, source + 1);
    } else {
        hkss_stringCopy(out, 10, "[string \"");
        unsigned __int64 length = strcspn(source, "\n\r");
        if (length > size - 17) {
            length = size - 14;
            hkss_stringCopy(out + 9, length + 1, source);
            hkss_stringCopy(out + 6 + length, 4, "...");
        } else if (length < strlen(source)) {
            hkss_stringCopy(out + 9, length + 1, source);
            hkss_stringCopy(out + 9 + length, 4, "...");
            length += 3;
        } else {
            hkss_stringCopy(out + 9, length + 1, source);
        }
        hkss_stringCopy(out + 9 + length, 3, "\"]");
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_CFunction hksi_lua_atpanic(lua_State *state, lua_CFunction panic) {
    lua_CFunction previous = state->m_global->m_panicFunction;
    state->m_global->m_panicFunction = panic;
    return previous;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static const int s_io_seek_file_mode[] = {SEEK_CUR, SEEK_SET, SEEK_END};
static const char * const s_io_seek_file_whencelist[] = {"cur", "set", "end", 0};

static int io_seek_file(lua_State * state) {
    HksFile * file = static_cast<io_file_handle *>(luaL_checkudata(state, 1, "FILE*"))->f;
    int whence = luaL_checkoption(state, 2, "cur", s_io_seek_file_whencelist);
    int offset = luaL_optinteger(state, 3, 0);
    if (!file)
        return luaL_error(state, "try to seek a closed file");

    hksf_clearerr(file);
    int result = hksf_fseek(file, offset, s_io_seek_file_mode[whence]);
    hksi_lua_settop(state, 0);
    if (result) {
        hksi_lua_pushnil(state);
        pushstrerror(state, 0);
        return 3;
    }
    hksi_lua_pushinteger(state, hksf_ftell(file));
    return 1;
}

void Parser::parseReturn() {
    m_lexer->readToken();
    if (isFollowBlock() || m_lexer->getCurrentToken() == ';') {
        m_acceptor->onReturnEmpty();
    } else {
        m_acceptor->onReturnListStart();
        const unsigned int count = parseExpressionList();
        m_acceptor->onReturnListEnd(count);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char * luaL_gsub(lua_State *state, const char *string, const char *pattern, const char *replacement) {
    unsigned __int64 length = strlen(pattern);
    const char * found = strstr(string, pattern);
    luaL_Buffer buffer;
    luaL_buffinit(state, &buffer);
    while (found && length) {
        luaL_addlstring(&buffer, string, found - string);
        luaL_addstring(&buffer, replacement);
        string = found + length;
        found = strstr(string, pattern);
    }
    luaL_addstring(&buffer, string);
    luaL_pushresult(&buffer);
    return hksi_lua_tostring(state, -1);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline unsigned __int64 Serializer::readKsSize() {
    unsigned __int64 position = m_bufferPos;
    if (position + sizeof(unsigned __int64) <= m_bufferSize) {
        m_bufferPos = position + sizeof(unsigned __int64);
        return *reinterpret_cast<const unsigned __int64 *>(m_buffer + position);
    }
    unsigned __int64 value;
    read(&value, sizeof(value));
    return value;
}

static int base_tonumber(lua_State *state) {
    luaL_checkany(state, 1);
    int base = luaL_optinteger(state, 2, 10);
    hksi_lua_settop(state, 1);
    if (base == 10) {
        if (hksi_lua_type(state, 1) == LUA_TNUMBER)
            return 1;
        float number = hksi_lua_tonumber(state, 1);
        if (number != 0.0f || hksi_lua_isnumber(state, 1)) {
            hksi_lua_pushnumber(state, number);
            return 1;
        }
    } else {
        const char * string = luaL_checklstring(state, 1, 0);
        luaL_argcheck(state, base >= 2 && base <= 36, 2, "base out of range");
        char * end;
        unsigned long number = strtoul(string, &end, base);
        if (string != end) {
            while (isspace(*end))
                ++end;
            if (*end == 0) {
                hksi_lua_pushnumber(state, static_cast<float>(number));
                return 1;
            }
        }
    }
    hksi_lua_pushnil(state);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_CFunction lua_atpanic(lua_State *state, lua_CFunction panic) { return hksi_lua_atpanic(state, panic); }

HksObject hks_obj_newlstringhashed(lua_State *state, const char *string, unsigned __int64 length, unsigned int hash) {
    return MakeString(state->m_global->m_stringTable.internHashed(state, string, length, hash));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onConstructorStart() {
    if (m_settings.isEmitStruct() && m_mkStructProto) {
        const unsigned int instruction = appendCodeABC(HKS_OPCODE_NEWSTRUCT, 0, 0, 0);
        appendCodeABx(HKS_OPCODE_DATA, 0, m_mkStructProto->getIndex());
        new (&m_tableConstructors.increment()) ConstructorState(&getTopExp(), instruction);
        m_tableConstructors.getTop().m_structProto = m_mkStructProto;
        new (&getTopExp()) ExpDescription(VRELOCABLE, instruction, TSTRUCT, m_mkStructProto);
        m_mkStructProto = 0;
    } else {
        const unsigned int instruction = appendCodeABC(HKS_OPCODE_NEWTABLE, 0, 0, 0);
        new (&m_tableConstructors.increment()) ConstructorState(&getTopExp(), instruction);
        new (&getTopExp()) ExpDescription(VRELOCABLE, static_cast<int>(instruction), TTABLE, 0);
    }
    fixExpressionToNextRegister(getTopExp());
}

// Every phase goes on with the next one, so that the work can be taken up again in the middle.
void GarbageCollector::markState_common(lua_State *state, VisitData_State *visitData, unsigned __int64 depth) {
    switch (visitData->m_data.m_phase) {
    case GC_STATE_MARKING_UPVALUES: {
        UpValue * upvalue = visitData->m_data.m_pending;
        while (upvalue) {
            markUpvalue(upvalue, &visitData->h2, depth - 1);
            upvalue = upvalue->m_next;
            visitData->m_data.m_pending = upvalue;
        }
        visitData->m_data.m_phase = GC_STATE_MARKING_GLOBAL_TABLE;
    }
    case GC_STATE_MARKING_GLOBAL_TABLE:
        visitData->m_data.m_phase = GC_STATE_MARKING_REGISTRY;
        markTable_extend(state->globals.v.table, &visitData->h2, depth - 1);
    case GC_STATE_MARKING_REGISTRY:
        if (stateIsMain(state)) {
            visitData->m_data.m_phase = GC_STATE_MARKING_PROTOTYPES;
            markTable_extend(state->m_global->m_registry.v.table, &visitData->h2, depth - 1);
    case GC_STATE_MARKING_PROTOTYPES:
            visitData->m_data.m_phase = GC_STATE_MARKING_SCRIPT_PROFILER;
            markTable_extend(state->m_global->m_structProtoByName, &visitData->h2, depth - 1);
    case GC_STATE_MARKING_SCRIPT_PROFILER:
            visitData->m_data.m_phase = GC_STATE_MARKING_FINALIZER_STATE;
    case GC_STATE_MARKING_FINALIZER_STATE:
            if (m_finalizerState)
                markState_extend(m_finalizerState, &visitData->h2, depth);
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_hks_dumpstats(lua_State *state) {
    HksGlobal * global = state->m_global;
    void (*log)(lua_State *, const char *, ...) = global->m_logFunction;
    unsigned int registrySize = global->m_registry.v.table->contiguousArraySize();
    unsigned int globalsSize = state->globals.v.table->getHashSize();
    unsigned int stringTableSize = global->m_stringTable.getSize();
    unsigned int stringTableCount = global->m_stringTable.getCount();
    unsigned __int64 highWaterMark = global->m_memory.getHighWaterMark();
    log(state, "HavokScriptVM:               %s\n", hksi_hks_getname(global->m_root));
    log(state, "Registry Array Size:  %d\n", registrySize);
    log(state, "Globals Hash Size:    %d\n", globalsSize);
    log(state, "Intern String Table:  %d allocated, %d used\n", stringTableSize, stringTableCount);
    log(state, "Max memory allocated: %d kilobytes\n", highWaterMark >> 10);
    log(state, "\n");
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

const char *Serializer::readCharacter(lua_State *apLua_State, void *apBuffer, unsigned __int64 *apValue) {
    *apValue = 1;
    return static_cast<Serializer *>(apBuffer)->nextCharacter();
}

void Parser::parseBreak() {
    m_acceptor->onBreak();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_assertCanUseForReffing(lua_State *apLua_State, const HksObject *apHksObject) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CompilerLexer::readString(const char quote) {
    while (m_reader.hasMore()) {
        char character = m_reader.getNext();
        if (character == quote)
            return;
        if (character == '\n' || character == '\r') {
            m_compilerState->signalError("unfinished string", CompilerToken(static_cast<int>(TK_STRING)));
        } else if (character != '\\') {
            m_currentBuffer.push(character);
        } else if (m_reader.hasMore()) {
            char escaped = m_reader.getNext();
            int decoded;
            switch (escaped) {
            case 'a':
                decoded = '\a';
                break;
            case 'b':
                decoded = '\b';
                break;
            case 'f':
                decoded = '\f';
                break;
            case 'n':
                decoded = '\n';
                break;
            case 'r':
                decoded = '\r';
                break;
            case 't':
                decoded = '\t';
                break;
            case 'v':
                decoded = '\v';
                break;
            case '\n':
            case '\r':
                m_currentBuffer.push('\n');
                skipNewline(escaped);
                continue;
            default:
                if (!isdigit(static_cast<unsigned char>(escaped))) {
                    m_currentBuffer.push(escaped);
                } else {
                    int digits = 0;
                    unsigned int value = 0;
                    do {
                        value = 10 * value + (escaped - '0');
                        if (digits >= 2 || !m_reader.hasMore() || !isdigit(static_cast<unsigned char>(m_reader.peekNext())))
                            break;
                        escaped = m_reader.getNext();
                        ++digits;
                    } while (digits < 3);
                    if (value > 255)
                        m_compilerState->signalError("escape sequence too large", CompilerToken(static_cast<int>(TK_STRING)));
                    else
                        m_currentBuffer.push(static_cast<char>(value));
                }
                continue;
            }
            m_currentBuffer.push(static_cast<char>(decoded));
        }
    }
    m_compilerState->signalError("unfinished string", CompilerToken(static_cast<int>(TK_EOS)));
}

void Parser::parseDefstruct() {
    checkCurrentToken(TK_NAME);
    m_acceptor->onDefstruct(m_lexer->getCurrentToken().getStr());
    m_lexer->readToken();
    int hasSlots = 0;
    while (m_lexer->getCurrentToken() != TK_END) {
        checkCurrentToken(TK_NAME);
        InternString * name = m_lexer->getCurrentToken().getStr();
        m_lexer->readToken();
        if (strcmp(name->getData(), "proxytable") == 0) {
            if (hasSlots)
                signalError("proxytable/meta definition must be at the start of the struct.");
            m_acceptor->onDefstructBacktable();
        } else if (strcmp(name->getData(), "meta") == 0) {
            if (hasSlots)
                signalError("proxytable/meta definition must be at the start of the struct.");
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            m_acceptor->onDefstructMetaslot(m_lexer->getCurrentToken().getStr());
            m_lexer->readToken();
        } else {
            hasSlots = 1;
            checkExpectedToken(':');
            checkCurrentToken(TK_NAME);
            m_acceptor->onDefstructDefSlot(name, m_lexer->getCurrentToken().getStr());
            m_lexer->readToken();
        }
        testNext(m_lexer, ';');
    }
    m_acceptor->onDefstructEnd();
    m_lexer->readToken();
}

const char * Serializer::nextCharacter() {
    if (m_bufferPos == m_bufferSize)
        renewReadBuffer();
    return &m_buffer[m_bufferPos++];
}

static const int s_io_setvbuf_file_modes[] = {_IONBF, _IOFBF, _IOLBF};
static const char * const s_io_setvbuf_file_modenames[] = {"no", "full", "line", 0};

static int io_setvbuf_file(lua_State * state) {
    HksFile * file = static_cast<io_file_handle *>(luaL_checkudata(state, 1, "FILE*"))->f;
    int mode = luaL_checkoption(state, 2, 0, s_io_setvbuf_file_modenames);
    int size = luaL_optinteger(state, 3, 512);
    if (!file)
        return luaL_error(state, "file already closed");

    hksi_lua_settop(state, 0);
    if (hksf_setVbuf(file, 0, s_io_setvbuf_file_modes[mode], size)) {
        hksi_lua_pushnil(state);
        pushstrerror(state, 0);
        return 3;
    }
    hksi_lua_pushboolean(state, 1);
    return 1;
}

void Debugger::SendValidateBreakpoint(Breakpoint *apBreakpoint, bool abValue) {}

void Serializer::renewReadBuffer() {
    const char *pValue = m_reader(m_state, m_readerData, &m_bufferSize);
    m_bufferPos = 0;
    m_buffer = pValue;
    if (!pValue)
        hksi_luaL_error(m_state, "Error reading from buffer");
}

void HashTable::setArraySize(lua_State *state, unsigned int size) {
    if (size > m_arraySize) {
        resize(state, size, getHashSize());
        GC_TABLE_REHASH_BARRIER(state->m_global->m_collector, this);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int getSourceOffset(HksFile *file) {
    int c = hksf_fgetc(file);
    if (c != '#') {
        hksf_fseek(file, 0, 0);
        return 0;
    }
    int offset = 1;
    do {
        if (c == -1)
            break;
        ++offset;
        c = static_cast<char>(hksf_fgetc(file));
    } while (c != '\n');
    return offset;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// 50 values at once go from the registers into the array.
void CodeGenerator::onConstructorNextField() {
    ConstructorState & constructor = m_tableConstructors.getTop();
    if (constructor.m_lastListItem.m_kind != VVOID) {
        fixExpressionToNextRegister(constructor.m_lastListItem);
        constructor.m_lastListItem.m_kind = VVOID;
        if (constructor.m_pendingArrayStores == 50) {
            flushList(constructor.m_tableExp->getInfo(), constructor.m_arraySize, 50);
            constructor.m_pendingArrayStores = 0;
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_dumpstats(lua_State *apLua_State) {
    hksi_hks_dumpstats(apLua_State);
}

int hks_obj_markUsedForReffing(lua_State *state, const HksObject *object) {
    if (objectType(object) == TTABLE)
        return object->v.table->prepareForReffing(state);
    return object->v.tstruct->getBackTable()->prepareForReffing(state);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

HksObject HashTable::getNext(HksObject *key) {
    if (objectType(key) == TNIL)
        return getNextArray(key);
    if (m_arraySize) {
        int index = toIntIndex(key);
        if (index > 0 && static_cast<unsigned int>(index - 1) < m_arraySize)
            return getNextArray(key);
    }
    return getNextHash(key);
}

void Serializer::write(const void *apBuffer, unsigned __int64 aiValue) {
    if (m_writer(m_state, apBuffer, aiValue, m_writerData) != 0)
        hksi_luaL_error(m_state, "Error writing to file");
}

static int base_tostring(lua_State *state) {
    luaL_checkany(state, 1);
    hksi_lua_settop(state, 1);
    if (!luaL_callmeta(state, 1, "__tostring"))
        hksL_tostring(state, 1);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_lua_close(lua_State *apLua_State) {}

void lua_close(lua_State *state) {
    state->m_global->m_heapAssertionFrequency = -1;
    hksi_hks_dumpstats(state);
    while (state->m_global->m_luaplusObjectList)
        state->m_global->m_luaplusObjectList->Reset();
    state->m_global->m_collector.shutdown();
    freeMemoryNoHeader(state, state->m_global->m_protoList.m_protoList, state->m_global->m_protoList.m_protoAllocSize * sizeof(StructProto *), Alloc_Struct_Proto_List);

    HksGlobal * global = state->m_global;
    global->m_stringTable.shutdown(state);
    void * userData;
    lua_Alloc allocator = global->m_memory.getAllocator(&userData);
    global->m_memory.shutdown();
    allocator(userData, global, sizeof(HksGlobal), 0);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int io_tostring(lua_State *state) {
    io_file_handle * handle = static_cast<io_file_handle *>(luaL_checkudata(state, 1, "FILE*"));
    hksi_lua_settop(state, 0);
    if (!handle->f)
        S_API_STACK_PUSH(state, hks_obj_newlstringhashed(state, "file (closed)", 13, 0x377b9582));
    else
        lua_pushfstring(state, "file (%p)", handle);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int return_file_error(lua_State *state, const char *fileName) {
    char message[80];
    strerror_s(message, sizeof(message), errno);
    lua_pushfstring(state, "cannot open %s: %s", fileName, message);
    return LUA_ERRFILE;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onConstructorEnd() {
    ConstructorState & constructor = m_tableConstructors.getTop();
    if (constructor.m_pendingArrayStores) {
        if (hasMultipleReturn(constructor.m_lastListItem)) {
            updateReturnCount(constructor.m_lastListItem, -1);
            flushList(constructor.m_tableExp->getInfo(), constructor.m_arraySize, -1);
            --constructor.m_arraySize;
        } else {
            if (constructor.m_lastListItem.m_kind != VVOID)
                fixExpressionToNextRegister(constructor.m_lastListItem);
            flushList(constructor.m_tableExp->getInfo(), constructor.m_arraySize, constructor.m_pendingArrayStores);
        }
    }
    unsigned int & instruction = getTopFunInst(constructor.m_newtableInstruction);
    instruction = SET_INSN_ARGB(instruction, int2fb(constructor.m_arraySize));
    instruction = SET_INSN_ARGC(instruction, int2fb(constructor.m_recordSize));
    m_tableConstructors.decrement();
}

void Serializer::persistReference(unsigned __int64 reference) {
    int tag = SERIALIZER_REFERENCE;
    write(&tag, sizeof(tag));
    write(&reference, sizeof(reference));
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static int lua_getinfo_ifunction(lua_State *state, HksClosure *function, lua_Debug *record, const char *what) {
    const Method * method = function->m_method;
    int pushLines = 0;
    int pushFunction = 0;
    for (; *what; ++what) {
        switch (*what) {
        case 'n':
            getFunctionName(state, record);
            if (method->m_debug) {
                if (method->m_debug->name)
                    record->name = method->m_debug->name->getData();
                if (!record->name)
                    record->name = "(anonymous)";
            } else {
                record->name = "(*stripped)";
            }
            break;
        case 'l':
            record->currentline = -1;
            if (method && method->m_debug && method->m_debug->lineInfo.size && record->callstack_level != -1) {
                const Method::DebugInfo * debug = method->m_debug;
                const hksInstruction * pc = getPC(state, record);
                if (pc)
                    record->currentline = debug->lineInfo.data[pc - method->instructions.data];
                else
                    record->currentline = debug->lineInfo.data[0];
            }
            break;
        case 'S':
            if (method->m_debug) {
                record->what = method->m_debug->line_defined == 0 ? "main" : "Lua";
                record->source = method->m_debug->source->getData();
                fillInShortSource(record->short_src, sizeof(record->short_src), record->source);
                record->linedefined = method->m_debug->line_defined;
                record->lastlinedefined = method->m_debug->last_line_defined;
            } else {
                record->what = "(*stripped)";
                record->source = "(*stripped)";
                fillInShortSource(record->short_src, sizeof(record->short_src), record->source);
                record->linedefined = record->lastlinedefined = -1;
            }
            break;
        case 'u':
            record->nups = method->num_upvals;
            record->nparams = method->num_params;
            record->ishksfunc = 0;
            break;
        case 'f':
            pushFunction = 1;
            break;
        case 'L':
            pushLines = 1;
            break;
        default:
            return 0;
        }
    }
    if (pushFunction)
        S_API_STACK_PUSH(state, MakePointer(function, TIFUNCTION));
    if (pushLines) {
        hksi_lua_checkstack(state, 3);
        hksi_lua_createtable(state, 1, 1);
        if (method && method->m_debug) {
            for (unsigned __int64 i = 0; i < method->m_debug->lineInfo.size; ++i) {
                hksi_lua_pushboolean(state, 1);
                hksi_lua_rawseti(state, -2, method->m_debug->lineInfo.data[i]);
            }
        }
    }
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int BytecodeReader::readBytecode(const char *name) {
    hksi_lua_createtable(m_state, 0, 0);
    m_prototypesDataPlace = hksi_lua_gettop(m_state);
    m_chunkName = name == HKS_DUMP_SIGNATURE ? "binary string" : name;

    BytecodeHeader header;
    int success = m_reader.readBytes<1>(reinterpret_cast<char *>(&header), sizeof(header));
    if (success) {
        success = memcmp(header.m_signature, HKS_DUMP_SIGNATURE, 4) == 0 && header.m_version == 0x51;
        m_formatVersion = header.m_format;
        success = success && m_formatVersion == 14;
        m_reader.m_endianSwap = header.m_littleEndian != 1;
        success = success && header.m_intSize == sizeof(int) && (header.m_sizeTSize == 4 || header.m_sizeTSize == 8);
        m_reader.m_sizeTSize = header.m_sizeTSize;
        success = success && header.m_instructionSize == sizeof(hksInstruction) && header.m_numberSize == sizeof(float) && !header.m_integral;
        if (success) {
            if (header.m_compatibility != HKS_COMPATIBILITY_SUMMARY) {
                pushCompatibilityErrorString(m_state, header.m_compatibility);
                return 0;
            }
            if (m_compilerSettings->getBytecodeSharingFormat() == HksCompilerSettings::BYTECODE_REFERENCED) {
                if (header.m_shared != 1) {
                    hksi_lua_pushlstring(m_state, "Attempting to load non-ref bytecode in BYTECODE_REFERENCED mode.", 64);
                    return 0;
                }
            } else if (static_cast<unsigned int>(m_compilerSettings->getBytecodeSharingFormat()) <= HksCompilerSettings::BYTECODE_INPLACE) {
                if (header.m_shared) {
                    hksi_lua_pushlstring(m_state, "Attempting to load ref bytecode in non-referenced mode.", 55);
                    return 0;
                }
                if (m_compilerSettings->getBytecodeSharingFormat() == HksCompilerSettings::BYTECODE_INPLACE && m_reader.m_endianSwap) {
                    hksi_lua_pushlstring(m_state, "Attempting to load inplace bytecode dumped with wrong endianess.", 64);
                    return 0;
                }
            }
        }

        // The types must have the same names and numbers as here.
        int value;
        char typeName[32];
#define CHECK_INT(expected) value = 0; success = success && m_reader.readInt(value) && value == (expected)
#define CHECK_TYPE(type) CHECK_INT(type); value = 0; \
    success = success && m_reader.readInt(value); \
    if (success) { \
        const __int64 length = value; \
        success = m_reader.readBytes<1>(typeName, length) && typeName[length - 1] == '\0' && strcmp(typeName, #type) == 0; \
    }
        CHECK_INT(13);
        CHECK_TYPE(TNIL);
        CHECK_TYPE(TBOOLEAN);
        CHECK_TYPE(TLIGHTUSERDATA);
        CHECK_TYPE(TNUMBER);
        CHECK_TYPE(TSTRING);
        CHECK_TYPE(TTABLE);
        CHECK_TYPE(TFUNCTION);
        CHECK_TYPE(TUSERDATA);
        CHECK_TYPE(TTHREAD);
        CHECK_TYPE(TIFUNCTION);
        CHECK_TYPE(TCFUNCTION);
        CHECK_TYPE(TUI64);
        CHECK_TYPE(TSTRUCT);
#undef CHECK_TYPE
#undef CHECK_INT
    }
    if (!success) {
        hksi_lua_pushlstring(m_state, "Header mismatch when loading bytecode.", 38);
    } else {
        m_method = static_cast<Method *>(getMemory(m_state, sizeof(Method), Alloc_IFunction_Hdr));
        memset(&m_method->num_upvals, 0, sizeof(Method) - sizeof(ChunkHeader));
        success = readFunction(m_method, 0) && StructProto::undumpPrototypes(m_state, m_prototypesDataPlace, this);
        const HashTable * prototypes = static_cast<const HashTable *>(hksi_lua_topointer(m_state, m_prototypesDataPlace));
        if (prototypes->getHashSize()) {
            if (m_compilerSettings->getBytecodeSharingFormat() == HksCompilerSettings::BYTECODE_DEFAULT) {
                success = success && updateStructBytecodes(m_method);
            } else {
                hksi_lua_pushlstring(m_state, "Attempt to load code that uses Structures in shared bytecode mode is not supported.", 83);
                return 0;
            }
        }
    }
    return success;
}

static int base_rawequal(lua_State *state) {
    luaL_checkany(state, 1);
    luaL_checkany(state, 2);
    hksi_lua_pushboolean(state, hksi_lua_rawequal(state, 1, 2));
    return 1;
}

// The number under which the object on the top was saved already, or zero.
unsigned __int64 Serializer::getReference() const {
    hksi_lua_pushvalue(m_state, -1);
    hksi_lua_rawget(m_state, 2);
    void * reference = hksi_lua_touserdata(m_state, -1);
    hksi_lua_pop(m_state, 1);
    return reinterpret_cast<unsigned __int64>(reference);
}

HksObject HashTable::getByNumber(float key) const {
    int index;
    if (m_arrayPart && hks_getIntegerValue(key, index)) {
        unsigned int position = index - 1;
        if (position < m_arraySize)
            return m_arrayPart[position];
    }
    if (m_hashPart) {
        const Node * node = &m_hashPart[HASH_NUMBER(m_mask, key)];
        do {
            if (node->getKeyType() == TNUMBER && node->getKeyNumber() == key)
                return node->m_value;
            node = getNextNodeInChain(node);
        } while (node);
    }
    return NilValue;
}

static int io_popen(lua_State *state) {
    const char * command = luaL_checklstring(state, 1, 0);
    const char * mode = luaL_optlstring(state, 2, "r", 0);
    void * userData;
    lua_Alloc allocator = lua_getallocf(state, &userData);
    HksFile * file = hksf_popen(command, mode, allocator, userData);
    if (!file) {
        hksi_lua_pushnil(state);
        pushstrerror(state, command);
        return 3;
    }
    createFileHandle(state, file, POPEN);
    return 1;
}

static int base_rawget(lua_State *state) {
    hksL_checktable(state, 1);
    luaL_checkany(state, 2);
    hksi_lua_settop(state, 2);
    hksi_lua_rawget(state, 1);
    return 1;
}

void Parser::parsePrefixExpression() {
    const CompilerToken &kCurrentToken = m_lexer->getCurrentToken();
    if (kCurrentToken.getId() != 40) {
        if (kCurrentToken.getId() != 0x400022) {
            signalError("unexpected symbol");
        } else {
            m_acceptor->onPrefixIdent(kCurrentToken.getStr());
            m_lexer->readToken();
        }
    } else {
        unsigned int uiLineNumber = m_lexer->getLineNumber();
        m_lexer->readToken();
        m_acceptor->onPrefixSubExpressionStart();
        parseExpression();
        m_acceptor->onPrefixSubExpressionEnd();
        checkExectedClosing(40, 41, uiLineNumber);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

// Leaves "./" and ".\" out.
static void cleanFileName(const char *in, char *out) {
    int count = 0;
    unsigned int dots = 0;
    while (*in) {
        if (++count == 259)
            break;
        char c = *in;
        if (c == '.') {
            ++dots;
        } else if (dots == 1 && (c == '/' || c == '\\')) {
            dots = 0;
        } else {
            if (dots) {
                for (unsigned int i = 0; i < dots; ++i)
                    *out++ = '.';
                dots = 0;
            }
            *out++ = *in;
        }
        ++in;
    }
    *out = 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int base_rawset(lua_State *state) {
    hksL_checktable(state, 1);
    luaL_checkany(state, 2);
    luaL_checkany(state, 3);
    hksi_lua_settop(state, 3);
    hksi_lua_rawset(state, -3);
    return 0;
}

static int base_select(lua_State *state) {
    int count = hksi_lua_gettop(state);
    luaL_checkany(state, 1);
    if (hksi_lua_isnumber(state, 1)) {
        int index = static_cast<int>(hksi_lua_tonumber(state, 1));
        if (index < 0)
            index += count;
        if (index <= 0)
            return luaL_error(state, "index out of bound");
        return ktl::kmax(count - index, 0);
    }
    hksi_lua_pushinteger(state, count - 1);
    return 1;
}

void CodeGenerator::onConstructorListFieldStart() {
    checkConstructorListAssign(m_tableConstructors.getTop().m_structProto);
    getExpStack().increment();
}

void Serializer::persistNil() {}

void CodeGenerator::onConstructorListFieldEnd() {
    ConstructorState & constructor = m_tableConstructors.getTop();
    checkLimit(constructor.m_arraySize, 0x7fffffff, "array items in a table constructor.");
    constructor.m_lastListItem = getExpStack().getTop();
    getExpStack().decrement();
    ++constructor.m_arraySize;
    ++constructor.m_pendingArrayStores;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaStateOutFile::Indent(unsigned int level) {
    char tabs[500];
    unsigned int i = 0;
    for (; i < level; ++i)
        tabs[i] = '\t';
    tabs[i] = '\0';
    Print(tabs);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Parser::parseField() {
    m_acceptor->onFieldSeparator();
    m_lexer->readToken();
    checkCurrentToken(0x400022);
    m_acceptor->onField(m_lexer->getCurrentToken().getStr());
    m_lexer->readToken();
}

void GarbageCollector::markStructProto(const StructProto *proto) {
    markInternString(proto->getName());
    for (unsigned __int64 i = 0; i < proto->getSlotsSize(); ++i)
        markInternString(proto->getSlot(static_cast<unsigned char>(i))->getName());
}

void Serializer::persistBoolean() {
    const int value = hksi_lua_toboolean(m_state, -1);
    write(&value, sizeof(value));
}

void CompilerLexer::skipNewline(char acValue) {
    if (m_reader.hasMore() != 0) {
        char cPeekNext = m_reader.peekNext();
        if (isNewline(cPeekNext) != 0 && cPeekNext != acValue)
            m_reader.skipNext();
        if (m_lineNumber >= 0x7FFFFFFF) {
            CompilerToken kCompilerToken;
            m_compilerState->signalError("chunk has too many lines", kCompilerToken);
        }
        ++m_lineNumber;
    }
}

void Serializer::persistLightUserData() {
    const void * value = hksi_lua_touserdata(m_state, -1);
    write(&value, sizeof(value));
}

HksObject HashTable::getValue(const HksObject *key) const {
    int type = objectType(key);
    if (type == TSTRING)
        return getByString(*key);
    if (type == TNUMBER)
        return getByNumber(key->v.number);
    const Node * node = findKeyPosition(key);
    if (node)
        return node->m_value;
    return NilValue;
}

void Parser::parseIndex() {
    unsigned int uiLineNumber = m_lexer->getLineNumber();
    m_lexer->readToken();
    m_acceptor->onIndexStart();
    parseExpression();
    m_acceptor->onIndexEnd();
    checkExectedClosing(91, 93, uiLineNumber);
}

void CodeGenerator::onRecordFieldStart() {
    m_tableConstructors.getTop().m_recordStartRegisters = getTopFun().m_firstFreeReg;
    getExpStack().increment();
}

void Serializer::persistNumber() {
    const float value = hksi_lua_tonumber(m_state, -1);
    write(&value, sizeof(value));
}

int GarbageCollector::markInternString(InternString *string) {
    if (!string->isStatic()) {
        int marked = !string->isBlack();
        string->setBlack();
        return marked;
    }
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

bool LuaState::DumpGlobals(const char *name, unsigned int flags, unsigned int maxIndentLevel) {
    LuaStateOutFile file;
    if (!file.Open(GetCState(), name))
        return false;
    return DumpGlobals(file, flags, maxIndentLevel);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int base_loadstring(lua_State *state) {
    unsigned __int64 length = 0;
    const char * string = luaL_checklstring(state, 1, &length);
    const char * name = luaL_optlstring(state, 2, string, 0);
    if (luaL_loadbuffer(state, string, length, name)) {
        hksi_lua_pushnil(state);
        hksi_lua_insert(state, -2);
        return 2;
    }
    return 1;
}

void CodeGenerator::onRecordFieldIdent(InternString *name) {
    checkLimit(m_tableConstructors.getTop().m_recordSize, 0x7fffffff, "hash items in a table constructor.");
    checkConstructorSlotAssign(m_tableConstructors.getTop().m_structProto, name);
    initConstantString(getExpStack().getTop(), name);
}

void Serializer::persistUserdata() {
    const unsigned __int64 size = hksi_lua_objlen(m_state, -1);
    const void * data = hksi_lua_touserdata(m_state, -1);
    write(&size, sizeof(size));
    write(data, size);
    if (!hksi_lua_getmetatable(m_state, -1))
        hksi_lua_pushnil(m_state);
    persistTop();
    hksi_lua_pop(m_state, 1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const char * fileReader(lua_State *, void *userData, unsigned __int64 *size) {
    fileReaderData * data = static_cast<fileReaderData *>(userData);
    if (data->specialFirstLine) {
        data->specialFirstLine = 0;
        data->buffer[0] = '\n';
        data->buffer[1] = 0;
        *size = 1;
        return data->buffer;
    }
    if (hksf_feof(data->file))
        return 0;
    *size = hksf_fread(data->buffer, 1, sizeof(data->buffer), data->file);
    return *size ? data->buffer : 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static inline int vm_execute(lua_State *state, const hksInstruction *pc, int level) {
    int result = 0;
    const HksBytecodeSharingMode mode = state->m_global->m_bytecodeSharingMode;
    if (mode == HKS_BYTECODE_SHARING_OFF)
        result = execute<0>(state, pc, level);
    else if (mode == HKS_BYTECODE_SHARING_ON)
        result = execute<1>(state, pc, level);
    else if (mode == HKS_BYTECODE_SHARING_SECURE)
        result = execute<2>(state, pc, level);
    return result;
}

void Parser::parseListField() {
    m_acceptor->onConstructorListFieldStart();
    parseExpression();
    m_acceptor->onConstructorListFieldEnd();
}

CompilerToken CompilerLexer::readTwoCharToken(const char first, const char second, const int id) {
    if (m_reader.hasMore() && m_reader.peekNext() == second) {
        m_reader.skipNext();
        return CompilerToken(id);
    }
    return CompilerToken(first);
}

inline void GarbageCollector::markUserdata_resume(ResumeData_Entry *entry, unsigned __int64 depth) {
    VisitData_Userdata visitData;
    visitData.h2.m_prev = 0;
    visitData.m_data = entry->Userdata;
    markUserdata_common(visitData.m_data.m_data, &visitData, depth);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const luaL_Reg ioFileFunctions[] = {
    {"__tostring", io_tostring},
    {"__gc", io_gc},
    {"close", io_close_file},
    {"flush", io_flush_file},
    {"lines", io_lines_file},
    {"read", io_read_file},
    {"seek", io_seek_file},
    {"setvbuf", io_setvbuf_file},
    {"write", io_write_file},
    {0, 0},
};

static const luaL_Reg ioFunctions[] = {
    {"write", io_write},
    {"read", io_read},
    {"close", io_close},
    {"flush", io_flush},
    {"lines", io_lines},
    {"input", io_input},
    {"output", io_output},
    {"type", io_type},
    {"open", io_open},
    {"tmpfile", io_tmpfile},
    {"popen", io_popen},
    {0, 0},
};

int luaopen_io(lua_State * state) {
    luaL_newmetatable(state, "FILE*");
    S_API_STACK_PUSH(state, hks_obj_newlstringhashed(state, "__index", 7, 0xf6fa1f49));
    hksi_lua_pushvalue(state, -2);
    hksi_lua_settable(state, -3);
    hksL_register(state, 0, ioFileFunctions, 1);
    hksi_lua_settop(state, -2);

    lua_createtable(state, 3, 0);
    void * allocatorData;
    lua_Alloc allocator = lua_getallocf(state, &allocatorData);
    FILE * output = stdout;
    void * userData = allocatorData;
    createFileHandle(state, hksf_wrapFileHandle(reinterpret_cast<_iobuf *>(output), allocator, userData), NOCLOSE);
    hksi_lua_rawseti(state, -2, 2);
    createFileHandle(state, hksf_wrapFileHandle(reinterpret_cast<_iobuf *>(stdin), allocator, userData), NOCLOSE);
    hksi_lua_rawseti(state, -2, 1);
    createFileHandle(state, hksf_wrapFileHandle(reinterpret_cast<_iobuf *>(stderr), allocator, userData), NOCLOSE);
    hksi_lua_rawseti(state, -2, 3);
    hksi_lua_replace(state, LUA_ENVIRONINDEX);

    hksL_register(state, "io", ioFunctions, 1);
    hksi_lua_rawgeti(state, LUA_ENVIRONINDEX, 2);
    hksi_lua_setfield(state, -2, "stdout");
    hksi_lua_rawgeti(state, LUA_ENVIRONINDEX, 1);
    hksi_lua_setfield(state, -2, "stdin");
    hksi_lua_rawgeti(state, LUA_ENVIRONINDEX, 3);
    hksi_lua_setfield(state, -2, "stderr");
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onIndexStart() {}

void Parser::parseRecordField() {
    m_acceptor->onRecordFieldStart();
    const CompilerToken &kCurrentToken = m_lexer->getCurrentToken();
    if (kCurrentToken.getId() == 0x400022) {
        m_acceptor->onRecordFieldIdent(kCurrentToken.getStr());
        m_lexer->readToken();
    } else {
        parseIndex();
    }
    checkExpectedToken(61);
    m_acceptor->onRecordFieldAssignment();
    parseExpression();
    m_acceptor->onRecordFieldEnd();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

bool LuaState::DumpGlobals(LuaStateOutFile &file, unsigned int flags, unsigned int maxIndentLevel) {
    LuaObject globals = GetGlobals();
    for (LuaTableIterator it(globals); it; it.Next()) {
        if (!(it.GetValue() == globals))
            DumpObject(file, it.GetKey(), it.GetValue(), flags, 0, maxIndentLevel);
    }
    return true;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void CodeGenerator::onIndexEnd() {
    resolveExpressionToValue(getTopExp());
}

CompilerToken CompilerLexer::readNumeral(const char first) {
    m_currentBuffer.push(first);
    while (m_reader.hasMore() && (isdigit(static_cast<unsigned char>(m_reader.peekNext())) || m_reader.peekNext() == '.'))
        advanceAndSave();
    if (m_reader.hasMore()) {
        char next = m_reader.peekNext();
        if (next == 'e' || next == 'E') {
            advanceAndSave();
            if (m_reader.hasMore()) {
                next = m_reader.peekNext();
                if (next == '+' || next == '-')
                    advanceAndSave();
            }
        }
    }
    while (m_reader.hasMore() && (isalnum(static_cast<unsigned char>(m_reader.peekNext())) || m_reader.peekNext() == '_'))
        advanceAndSave();
    m_currentBuffer.push('\0');
    m_currentBuffer.replaceChar('.', m_localeDecPoint);

    int type = bufferLiteralType();
    if (type == TK_NUMBER) {
        float value;
        if (!stringToNumber(m_currentBuffer.getBuffer(), m_currentBuffer.getDataLen() - 1, value)) {
            // The locale may have changed since the last number.
            const lconv * locale = localeconv();
            char oldPoint = m_localeDecPoint;
            m_localeDecPoint = locale ? *locale->decimal_point : '.';
            m_currentBuffer.replaceChar(oldPoint, m_localeDecPoint);
            if (!stringToNumber(m_currentBuffer.getBuffer(), m_currentBuffer.getDataLen() - 1, value)) {
                m_currentBuffer.replaceChar(m_localeDecPoint, '.');
                m_currentBuffer.pop();
                m_compilerState->signalError("malformed number", CompilerToken(type));
                return CompilerToken(static_cast<int>(TK_EOS));
            }
        }
        return CompilerToken(type, value);
    } else {
        char * end;
        const char * digits = m_currentBuffer.getBuffer() + 2;
        unsigned __int64 value = _strtoui64(digits, &end, 16);
        if (end == digits || digits + (m_currentBuffer.getDataLen() - 5) != end) {
            m_currentBuffer.pop();
            m_compilerState->signalError("malformed int literal", CompilerToken(type));
        }
        if (type == TK_64BIT_LITERAL)
            return CompilerToken(type, value);
        if (!(value & 15))
            return CompilerToken(type, value);
        m_currentBuffer.pop();
        m_compilerState->signalError("60-bit literal must have lowest 4 bits zero", CompilerToken(type));
        return CompilerToken(type, value);
    }
}

void GarbageCollector::markUserdata_extend(UserData *userData, VisitData_Header *previous, unsigned __int64 depth) {
    if (userData->isBlack())
        return;
    userData->setBlack();
    m_stepsLeft -= m_costs.m_markObject;

    VisitData_Userdata visitData;
    visitData.h2.m_prev = previous;
    visitData.m_data.h.m_type = TUSERDATA;
    visitData.m_data.m_data = userData;
    if (userData->m_env)
        markTable_extend(userData->m_env, &visitData.h2, depth - 1);
    checkIncrement(&visitData.h2);
    checkDepth(depth, &visitData.h2);
    markUserdata_common(userData, &visitData, depth);
}

void Serializer::persistString() {
    unsigned __int64 length;
    const char * string = hksi_lua_tolstring(m_state, -1, &length);
    write(&length, sizeof(length));
    write(string, length);
}

HksObject HashTable::getByString(const HksObject key) const {
    if (m_hashPart) {
        const Node * node = &m_hashPart[STRING_HASH(m_mask, RegString(key))];
        do {
            if (string_equal(node->m_key, key))
                return node->m_value;
            node = getNextNodeInChain(node);
        } while (node);
    }
    return NilValue;
}

void CodeGenerator::onExpressionIndexStart() {
    fixExpressionToAnyRegister(getTopExp());
    getExpStack().increment();
}

void vm_call_internal(lua_State *state, void *numArgs, int numResults, const hksInstruction *pc) {
    hksi_lua_checkstack(state, numResults);
    HksObject * top = state->m_apistack.top;
    HksObject * function = top - (reinterpret_cast<__int64>(numArgs) + 1);
    __int64 offset = function - state->m_apistack.bottom;

    switch (objectType(function)) {
    default: {
        state->m_apistack.top = non_function_call(state, function, top);
        function = state->m_apistack.bottom + offset;
        const int type = objectType(function);
        if (type == TIFUNCTION)
            goto luaFunction;
        if (type == TCFUNCTION)
            goto cFunction;
        hksi_luaL_error(state, "Attempt to call a %s value", hksi_lua_typename(state, type));
        break;
    }
    case TCFUNCTION:
    cFunction: {
        const cclosure * closure = function->v.cClosure;
        state->m_callStack.functionCall_forceinlined<0>(state, numResults, function, state->m_apistack.top, pc);
        state->m_callStack.cFunctionReturn<0>(state, callCFunction(state, closure));
        break;
    }
    case TIFUNCTION:
    luaFunction: {
        if (++state->m_numberOfCCalls > 128)
            hksi_luaL_error(state, "C stack overflow: too many (%d) nested C function calls.\n", 128);
        HksClosure * closure = function->v.closure;
        state->m_callStack.functionCall<1>(state, numResults, function, state->m_apistack.top, pc);
        int count = vm_execute(state, closure->m_cache.inst, 0);
        state->m_callStack.functionReturn(state, count, state->m_apistack.top - count, false);
        --state->m_numberOfCCalls;
        break;
    }
    }
}

void Serializer::persistTable() {
    const HashTable * table = m_state->m_apistack.top[-1].v.table;
    const unsigned __int64 hashSize = table->getHashSize();
    const unsigned __int64 arraySize = table->getArraySize();
    write(&hashSize, sizeof(hashSize));
    write(&arraySize, sizeof(arraySize));
    if (!hksi_lua_getmetatable(m_state, -1))
        hksi_lua_pushnil(m_state);
    persistTop();
    hksi_lua_pop(m_state, 1);

    hksi_lua_pushnil(m_state);
    while (hksi_lua_next(m_state, -2)) {
        hksi_lua_pushvalue(m_state, -2);
        persistTop();
        hksi_lua_pop(m_state, 1);
        persistTop();
        hksi_lua_pop(m_state, 1);
    }
    hksi_lua_pushnil(m_state);
    persistTop();
    hksi_lua_pop(m_state, 1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksL_loadfile(lua_State *state, const HksCompilerSettings &settings, const char *fileName) {
    void * userData;
    lua_Alloc allocator = lua_getallocf(state, &userData);
    HksFile * file = hksf_fopen(fileName, "rb", allocator, userData);
    if (!file)
        return return_file_error(state, fileName);

    char cleanName[264];
    cleanFileName(fileName, cleanName);
    const char * chunkName = lua_pushfstring(state, "@%s", cleanName);
    int nameIndex = hksi_lua_gettop(state);

    fileReaderData data;
    data.file = file;
    data.specialFirstLine = getSourceOffset(file);
    int result = hks_load(state, settings, fileReader, &data, chunkName);
    lua_remove(state, nameIndex);
    hksf_fclose(file, true);
    return result;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onExpressionIndexEnd() {
    ExpDescription & key = getExpStack().pop();
    indexExpression(getExpStack().getTop(), key);
}

void CodeGenerator::checkConstructorListAssign(const StructProto *apStructProto) {
    if (m_settings.isEmitStruct() != 0 && apStructProto && apStructProto->hasBacking() == 0)
        signalError("Attempt to assign to number indexes on instances of structure '%s' is not allowed.", apStructProto->getName());
}

void Parser::parseStructConstructor() {
    m_lexer->readToken();
    checkCurrentToken(0x400022);
    m_acceptor->onMkStructStart(m_lexer->getCurrentToken().getStr());
    m_lexer->readToken();
    parseConstructor();
    m_acceptor->onMkStructEnd();
}

void CodeGenerator::onRecordFieldAssignment() {
    ++m_tableConstructors.getTop().m_recordSize;
    m_tableConstructors.getTop().m_recordKeyRegister = transformExpressionToRK(getTopExp());
    m_tableConstructors.getTop().m_recordKey = getTopExp();
    StructResolutionChain chain;
    checkStructSlotConstruct(m_tableConstructors.getTop().m_structProto, getTopExp(), ExpDescription(VVOID), chain);
    getTopExp().m_kind = VVOID;
}

void Parser::parseConstructor() {
    const unsigned int line = m_lexer->getLineNumber();
    m_acceptor->onConstructorStart();
    checkExpectedToken('{');
    while (m_lexer->getCurrentToken() != '}') {
        m_acceptor->onConstructorNextField();
        switch (m_lexer->getCurrentToken().getId()) {
        case '[':
            parseRecordField();
            break;
        case TK_NAME:
            if (m_lexer->peekNextToken() == '=')
                parseRecordField();
            else
                parseListField();
            break;
        default:
            parseListField();
            break;
        }
        CompilerLexer * lexer = m_lexer;
        const int separator = lexer->getCurrentToken().getId();
        if (separator != ',' && separator != ';')
            break;
        lexer->readToken();
    }
    checkExectedClosing('{', '}', line);
    m_acceptor->onConstructorEnd();
}

static void registerGlobalFunctionWithClosure(lua_State *state, lua_CFunction function, const char *name, lua_CFunction helper, const char *helperName) {
    hksi_lua_pushstring(state, name);
    hks_pushcclosure(state, helper, 0, helperName, 1, 0);
    hks_pushcclosure(state, function, 1, name, 1, 0);
    hksi_lua_settable(state, LUA_GLOBALSINDEX);
}

void CodeGenerator::emitTypeCheck(const CodeGenerator::FunctionGenerationState::TypeInfo &arTypeInfo, unsigned int auiValue) {
    if (arTypeInfo.m_type != TSTRUCT) {
        if (static_cast<unsigned int>(arTypeInfo.m_type + 1) > 1)
            appendCodeABx(HKS_OPCODE_CHECKTYPE, auiValue, arTypeInfo.m_type);
    } else {
        appendCodeABx(HKS_OPCODE_CHECKTYPES, auiValue, arTypeInfo.m_proto->getIndex());
    }
}

void GarbageCollector::markUserdata_common(UserData *userData, VisitData_Userdata *visitData, unsigned __int64 depth) {
    Metatable * metatable = userData->m_meta;
    if (metatable) {
        if (metatable->isStruct())
            markStruct_extend(metatable->toStruct(), &visitData->h2, depth - 1);
        else
            markTable_extend(metatable->toTable(), &visitData->h2, depth - 1);
    }
}

void CodeGenerator::onRecordFieldEnd() {
    ConstructorState & constructor = m_tableConstructors.getTop();
    const unsigned int value = transformExpressionToRK(getTopExp());
    if (m_settings.isEmitStruct() && constructor.m_structProto) {
        StructResolutionChain chain;
        const StructAssignmentType type = checkStructSlotConstruct(constructor.m_structProto, constructor.m_recordKey, getTopExp(), chain);
        if (type != STRUCT_ASSIGN_BACKING)
            --constructor.m_recordSize;
        if (type == STRUCT_ASSIGN_NIL) {
            appendCodeABC(HKS_OPCODE_SETSLOTN, constructor.m_tableExp->getInfo(), 0, chain.m_chain[0].m_slot->getSlotPosIndex());
        } else if (type == STRUCT_ASSIGN_NOTP) {
            appendCodeABC(HKS_OPCODE_SETSLOTI, constructor.m_tableExp->getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex(), value);
        } else if (type == STRUCT_ASSIGN_GEN) {
            if (chain.m_resultType == TSTRUCT) {
                appendCodeABC(HKS_OPCODE_SETSLOTS, constructor.m_tableExp->getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex(), value);
                appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultProto->getIndex());
            } else {
                appendCodeABC(HKS_OPCODE_SETSLOT, constructor.m_tableExp->getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex(), value);
                appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultType);
            }
        } else if (type == STRUCT_ASSIGN_RUNTIME || type == STRUCT_ASSIGN_BACKING) {
            appendCodeABC(HKS_OPCODE_SETTABLE, constructor.m_tableExp->getInfo(), constructor.m_recordKeyRegister, value);
        }
    } else {
        appendCodeABC(HKS_OPCODE_SETTABLE, constructor.m_tableExp->getInfo(), constructor.m_recordKeyRegister, value);
    }
    getTopFun().m_firstFreeReg = constructor.m_recordStartRegisters;
    getExpStack().decrement();
}

HksObject HashTable::getArrayValue(int key) const {
    unsigned int index = key - 1;
    if (index < m_arraySize)
        return m_arrayPart[index];
    if (m_hashPart) {
        const Node * node = &m_hashPart[HASH_INTEGER(m_mask, key)];
        do {
            if (node->getKeyType() == TNUMBER && node->getKeyNumber() == static_cast<float>(key))
                return node->m_value;
            node = getNextNodeInChain(node);
        } while (node);
    }
    return NilValue;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const luaL_Reg baseFunctions[] = {
    {"print", base_print},
    {"next", base_next},
    {"type", base_type},
    {"istable", base_istable},
    {"unpack", base_unpack},
    {"tonumber", base_tonumber},
    {"tostring", base_tostring},
    {"rawequal", base_rawequal},
    {"rawget", base_rawget},
    {"rawset", base_rawset},
    {"select", base_select},
    {"pcall", base_pcall},
    {"xpcall", base_xpcall},
    {"dofile", base_dofile},
    {"load", base_load},
    {"loadfile", base_loadfile},
    {"error", base_error},
    {"assert", base_assert},
    {"collectgarbage", base_collectgarbage},
    {"getmetatable", base_getmetatable},
    {"setmetatable", base_setmetatable},
    {"setfenv", base_setfenv},
    {"getfenv", base_getfenv},
    {"newproxy", base_newproxy},
    {"loadstring", base_loadstring},
    {0, 0},
};

int luaopen_base(lua_State * state) {
    hksi_lua_pushvalue(state, LUA_GLOBALSINDEX);
    hksL_register(state, 0, baseFunctions, 1);
    registerGlobalFunctionWithClosure(state, base_pairs, "pairs", vm_intern_next, "pairs helper");
    registerGlobalFunctionWithClosure(state, base_ipairs, "ipairs", vm_intern_inext, "ipairs helper");
    registerGlobalFunctionWithClosure(state, base_hpairs, "hpairs", hks_next_placeholder, "next helper");

    S_API_STACK_PUSH(state, hks_obj_newlstringhashed(state, "_G", 2, 0x29090168));
    hksi_lua_pushvalue(state, LUA_GLOBALSINDEX);
    hksi_lua_settable(state, LUA_GLOBALSINDEX);

    S_API_STACK_PUSH(state, hks_obj_newlstringhashed(state, "_VERSION", 8, 0x6a79c2f4));
    S_API_STACK_PUSH(state, hks_obj_newlstringhashed(state, "$release r$build", 16, 0xc0fdaf83));
    hksi_lua_settable(state, LUA_GLOBALSINDEX);

    luaopen_coroutine(state);
    return 2;
}

int hksi_lua_getinfo(lua_State *state, const char *what, lua_Debug *record) {
    HksObject function;
    if (*what == '>') {
        if (hksi_lua_gettop(state) < 1)
            return 0;
        HksObject * top = state->m_apistack.top - 1;
        function = *top;
        ++what;
        state->m_apistack.top = top;
        record->is_tail_call = 0;
        record->callstack_level = -1;
    } else {
        if (record->is_tail_call) {
            record->what = "tail";
            record->source = "=(tail call)";
            hkss_stringCopy(record->short_src, sizeof(record->short_src), "(tail call)");
            record->namewhat = "";
            record->name = "";
            int pushLines = 0;
            int pushFunction = 0;
            for (; *what; ++what) {
                if (*what == 'f')
                    pushFunction = 1;
                else if (*what == 'L')
                    pushLines = 1;
            }
            if (pushFunction)
                hksi_lua_pushnil(state);
            if (pushLines)
                hksi_lua_pushnil(state);
            return 1;
        }
        function = *state->m_callStack.getFunction(state, record->callstack_level);
    }
    switch (RegType(function)) {
    case TIFUNCTION:
        return lua_getinfo_ifunction(state, function.v.closure, record, what);
    case TCFUNCTION:
        return lua_getinfo_cfunction(state, function.v.cClosure, record, what);
    }
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::resolveTypeDecoration(InternString *apInternString, HksObjectType &arHksObjectType, const StructProto *&arValue) {
    HksObjectType eResolveType = StructUtil::resolveType(apInternString);
    arValue = 0;
    if (eResolveType != TANY) {
        if (eResolveType != TNONE) {
            if (eResolveType != TSTRUCT)
                arHksObjectType = eResolveType;
            else
                signalError("Type declaration 'struct' is not allowed.");
        } else {
            const StructProto *pFindProto = StructUtil::findProto(m_state, apInternString);
            if (pFindProto) {
                arHksObjectType = TSTRUCT;
                arValue = pFindProto;
            } else {
                signalError("Type declaration '%s' does not match any built-in type or structure.", apInternString);
            }
        }
    } else {
        arHksObjectType = TNONE;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_loadfile(lua_State *apLua_State, const char *apString) {
    return hksL_loadfile(apLua_State, apLua_State->m_global->m_compilerSettings, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline void GarbageCollector::markClosure_resume(ResumeData_Entry *entry, unsigned __int64 depth) {
    VisitData_Closure visitData;
    visitData.h2.m_prev = 0;
    visitData.m_data = entry->Closure;
    markClosure_common(entry->Closure.m_closure, &visitData, depth);
}

// Closures of the same function share its bytecode, which the references know by its address.
void Serializer::persistMethod() {
    HksClosure * closure = m_state->m_apistack.top[-1].v.closure;
    hksi_lua_pushlightuserdata(m_state, closure->m_method);
    unsigned __int64 reference = getReference();
    if (reference) {
        hksi_lua_pop(m_state, 1);
        persistReference(reference);
    } else {
        createPersistReference();
        hksi_lua_pop(m_state, 1);
        int tag = SERIALIZER_FENCE;
        write(&tag, sizeof(tag));
        if (hksi_lua_dump(m_state, m_writer, m_writerData))
            hksi_luaL_error(m_state, "Error saving lua function");
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const char * bufferReader(lua_State *, void *userData, unsigned __int64 *size) {
    bufferReaderData * data = static_cast<bufferReaderData *>(userData);
    if (data->m_size == 0)
        return 0;
    *size = data->m_size;
    data->m_size = 0;
    return data->m_data;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::markClosure_extend(HksClosure *closure, VisitData_Header *previous, unsigned __int64 depth) {
    if (closure->isBlack())
        return;
    closure->setBlack();

    VisitData_Closure visitData;
    visitData.h2.m_prev = previous;
    visitData.m_data.h.m_type = TIFUNCTION;
    visitData.m_data.m_closure = closure;
    visitData.m_data.m_index = -2;
    decrementCheckIncrement(m_costs.m_markObject, &visitData.h2);
    checkDepth(depth, &visitData.h2);
    markClosure_common(closure, &visitData, depth);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksL_loadnamedstring(lua_State *state, const HksCompilerSettings &settings, const char *string, unsigned __int64 length, const char *name) {
    char chunkName[260];
    hkss_stringPrint(chunkName, sizeof(chunkName), "=%s", name);
    return hksL_loadbuffer(state, settings, string, length, chunkName);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionParamTyped(InternString *apInternString, InternString *apInternString2) {
    HksObjectType eHksObjectType = TNONE;
    const StructProto *pStructProto = 0;
    resolveTypeDecoration(apInternString2, eHksObjectType, pStructProto);
    createLocalVariable(apInternString, getTopFun().m_numParams, eHksObjectType, pStructProto);
    ++getTopFun().m_numParams;
}

void Serializer::persistFunction() {
    if (hksi_lua_iscfunction(m_state, -1))
        hksi_luaL_error(m_state, "Cannot save a C function. The function address is 0x%p (use the map file to find the function)", m_state->m_apistack.top[-1].v.cClosure->m_function);
    persistMethod();
    createPersistReference();
    hksi_lua_getfenv(m_state, -1);
    if (hksi_lua_equal(m_state, -1, LUA_GLOBALSINDEX)) {
        hksi_lua_pop(m_state, 1);
        hksi_lua_pushnil(m_state);
    }
    persistTop();
    hksi_lua_pop(m_state, 1);
    HksClosure * closure = m_state->m_apistack.top[-1].v.closure;
    const int count = closure->m_method->num_upvals;
    write(&count, sizeof(count));
    for (int i = 0; i < count; ++i)
        persistUpValue(closureGetUpValue(closure, i));
}

void CodeGenerator::emitExpressionListEntryTyping(const ExpDescription &expression) {
    if (getTopFun().m_expListStack.getTop().m_hasTypeConstraints) {
        const FunctionGenerationState::TypeInfo type = getTopFun().m_expListStack.getTop().m_typeConstraints.pop();
        if (type.m_type != TNONE && checkTypedAssign(type.m_type, type.m_proto, expression))
            emitTypeCheck(type, expression.getInfo());
    }
}

void Parser::parseFunctionArguments() {
    const unsigned int line = m_lexer->getLineNumber();
    m_acceptor->onFunctionArgumentsStart();
    switch (m_lexer->getCurrentToken().getId()) {
    case '(':
        if (m_lexer->getLineNumber() != m_lexer->getLastLineNumber())
            signalError("ambiguous syntax (function call x new statement)");
        m_lexer->readToken();
        if (m_lexer->getCurrentToken() == ')') {
            m_acceptor->onFunctionArgumentsEmpty();
        } else {
            m_acceptor->onFunctionArgumentsListStart();
            parseExpressionList();
            m_acceptor->onFunctionArgumentsListEnd();
        }
        checkExectedClosing('(', ')', line);
        break;
    case '{':
        m_acceptor->onFunctionArgumentsTable();
        parseConstructor();
        break;
    case TK_STRING:
        m_acceptor->onFunctionArgumentsLiteral(m_lexer->getCurrentToken().getStr());
        m_lexer->readToken();
        break;
    default:
        signalError("function arguments expected");
        break;
    }
    m_acceptor->onFunctionArgumentsEnd(line);
}

// The index counts the upvalues down. Before them it is -2 for the environment and -1 for none marked yet.
void GarbageCollector::markClosure_common(HksClosure *closure, VisitData_Closure *visitData, unsigned __int64 depth) {
    int index = visitData->m_data.m_index;
    if (index == -2) {
        index = -1;
        visitData->m_data.m_index = -1;
        if (closure->m_env)
            markTable_extend(closure->m_env, &visitData->h2, depth - 1);
    }
    if (index == -1) {
        index = closure->m_method->num_upvals;
        visitData->m_data.m_index = index;
    }

    if (index > 0) {
        UpValue ** upvalues = &closure->m_upvalues[index];
        do {
            --index;
            visitData->m_data.m_index = index;
            UpValue * upvalue = *--upvalues;
            if (upvalue)
                markUpvalue(upvalue, &visitData->h2, depth - 1);
        } while (index);
    }

    if (!closure->m_method->isBlack()) {
        int count = markMethod(closure->m_method);
        m_stepsLeft -= m_costs.m_markObject * count;
    }
}

static __forceinline hksInstruction * getNextInstruction(lua_State *state, const Method *method, hksInstruction *pc, int &success, unsigned __int64 offset) {
    hksInstruction * next = pc + offset;
    if (next < method->instructions.data + method->instructions.size)
        return next;
    hksi_lua_pushlstring(state, "Malformed bytecode stream", 25);
    success = 0;
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_hksL_loadbuffer(lua_State *state, const HksCompilerSettings &settings, const char *buffer, unsigned __int64 size, const char *name) {
    bufferReaderData data;
    data.m_data = buffer;
    data.m_size = size;

    char cleanName[259];
    char * out = cleanName;
    if (name != buffer && strlen(name) < sizeof(cleanName)) {
        if (*name != '=' && *name != '@') {
            cleanName[0] = '@';
            out = cleanName + 1;
        }
        cleanFileName(name, out);
        name = cleanName;
    }
    return hksi_hks_load(state, settings, bufferReader, &data, name);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onLocalDefinedTyped(InternString *name, InternString *typeName) {
    HksObjectType type = TNONE;
    const StructProto * proto;
    resolveTypeDecoration(typeName, type, proto);
    createLocalVariable(name, getTopFun().m_localsLHSCount, type, proto);
    if (type == TSTRUCT)
        getTopFun().m_assignmentLHSTypes.increment() = FunctionGenerationState::TypeInfo(proto);
    else
        getTopFun().m_assignmentLHSTypes.increment() = FunctionGenerationState::TypeInfo(type);
    ++getTopFun().m_localsLHSCount;
}

// The name of a function for error messages, such as a.b:c.
InternString * CodeGenerator::buildFunctionName() {
    char buffer[512];
    unsigned __int64 length = 0;
    for (HksDynamicVector<NamePart, 4, 2>::iterator it = m_functionNameStack.getStartIterator(); it.getValue(); it.next()) {
        const NamePart * part = it.getValue();
        switch (part->m_type) {
        case NamePart::FIELD:
            buffer[length++] = '.';
            break;
        case NamePart::SELF:
            buffer[length++] = ':';
            break;
        default:
            break;
        }
        const unsigned __int64 size = ktl::kmin<unsigned __int64>(part->m_name->getLength(), sizeof(buffer) - length);
        memcpy(buffer + length, part->m_name->getData(), size);
        length += size;
    }
    m_functionNameStack.reset();
    buffer[ktl::kmin<unsigned __int64>(length, sizeof(buffer) - 1)] = '\0';
    if (length)
        return m_state->m_global->m_stringTable.internPinned(m_state, buffer, length);
    return 0;
}

const CompilerToken & CompilerLexer::peekNextToken() {
    m_nextToken = getToken();
    return m_nextToken;
}

int BytecodeReader::convertLoadedProtoIdToNewId(HashTable *prototypes, unsigned int loadedId, unsigned short &id) {
    HksObject key;
    key.v.ptr = reinterpret_cast<void *>(static_cast<unsigned __int64>(loadedId));
    key.t = TLIGHTUSERDATA;
    HksObject value = prototypes->getValue(&key);
    if (RegType(value) != TLIGHTUSERDATA) {
        signalError("Malformed opcode stream: not all referenced prototypes serialized.");
        return 0;
    }
    id = static_cast<unsigned short>(reinterpret_cast<unsigned __int64>(value.v.ptr));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_getinfo(lua_State *apLua_State, const char *apString, lua_Debug *apLua_Debug) {
    return hksi_lua_getinfo(apLua_State, apString, apLua_Debug);
}

void hksi_lua_call(lua_State *state, int numArgs, int numResults) { vm_call(state, numArgs, numResults, 0); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CompilerLexer::readFirstToken() {
    m_currentBuffer.reset();
    if (!m_reader.hasMore()) {
        m_curToken = CompilerToken(static_cast<int>(TK_EOS));
    } else {
        char next = m_reader.peekNext();
        switch (next) {
        case '\xef':
        case '\xfe':
        case '\xff':
        case '\0':
            m_curToken = readBOM();
            break;
        default:
            m_curToken = getToken();
            break;
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char * hksi_lua_getlocal(lua_State *state, lua_Debug *record, int n) {
    const char * name = getlocal(state, record, n);
    if (name)
        S_API_STACK_PUSH(state, state->m_callStack.getBase(state, record->callstack_level)[n - 1]);
    return name;
}

void lua_call(lua_State *apLua_State, int aiValue, int aiValue2) {
    hksi_lua_call(apLua_State, aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForListIteratorTyped(InternString *name, InternString *typeName) {
    HksObjectType type = TNONE;
    const StructProto * proto = 0;
    resolveTypeDecoration(typeName, type, proto);
    createLocalVariable(name, getTopFun().m_loopStack.getTop().m_fordata.m_numVars++, type, proto);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_lua_pcall(lua_State *state, int numArgs, int numResults, int errorFunction) {
    int base = static_cast<int>(state->m_apistack.base - state->m_apistack.bottom);
    int top = static_cast<int>(state->m_apistack.top - state->m_apistack.bottom);
    int level = state->m_callStack.getLevel();
    int numberOfCCalls = state->m_numberOfCCalls;
    bool inHook = state->m_debugHook.m_inuse;

    int status = runProtected(state, vm_call_internal, reinterpret_cast<void *>(static_cast<__int64>(numArgs)), numResults);
    if (status == 0)
        return 0;

    if (errorFunction) {
        int index = (errorFunction < 0 ? top : base - 1) + errorFunction;
        const HksObject * handler = state->m_apistack.bottom + index;
        int handlerStatus = 1;
        if (hks_obj_isfunction(handler)) {
            hks_obj_push(state, handler);
            hksi_lua_insert(state, -2);
            handlerStatus = runProtected(state, vm_call_internal, reinterpret_cast<void *>(1), 1);
        }
        if (handlerStatus)
            status = LUA_ERRERR;
    }

    state->m_numberOfCCalls = numberOfCCalls;
    state->m_callStack.recoverFromError(state, level, state->m_apistack.bottom + (static_cast<__int64>(top) - numArgs));
    HksObject * error = state->m_apistack.top - 1;
    state->m_apistack.base = state->m_apistack.bottom + base;
    state->m_apistack.top = state->m_apistack.bottom + (static_cast<__int64>(top) - (numArgs + 1));
    S_API_STACK_PUSH(state, *error);
    if (state->m_debugHook.m_inuse && !inHook) {
        state->m_callStack.endCHook();
        state->m_debugHook.m_inuse = inHook;
    }
    return status;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// Replaces the numbers that the structures had in the writing machine.
int BytecodeReader::updateStructBytecodes(Method *method) {
    HashTable * prototypes = static_cast<HashTable *>(const_cast<void *>(hksi_lua_topointer(m_state, m_prototypesDataPlace)));
    int success = 1;
    for (hksInstruction * pc = const_cast<hksInstruction *>(method->instructions.data); success && pc < method->instructions.data + method->instructions.size; ++pc) {
        unsigned short id;
        const unsigned __int64 opcode = static_cast<unsigned char>(pc->code >> 25) & 0x7f;
        if (opcode == HKS_OPCODE_NEWSTRUCT || opcode == HKS_OPCODE_SETSLOTS) {
            hksInstruction * data = getNextInstruction(m_state, method, pc, success, 1);
            id = 0;
            if (success && convertLoadedProtoIdToNewId(prototypes, getPrototypeOperand(data), id)) {
                success = 1;
                setPrototypeOperand(data, id);
            } else {
                success = 0;
            }
        } else if (opcode == HKS_OPCODE_SETSLOTMT) {
            if (((pc->code >> 21) & 15) != TSTRUCT)
                continue;
            hksInstruction * data = getNextInstruction(m_state, method, pc, success, 1);
            id = 0;
            if (success && convertLoadedProtoIdToNewId(prototypes, getPrototypeOperand(data), id)) {
                success = 1;
                setPrototypeOperand(data, id);
            } else {
                success = 0;
            }
        } else if (opcode == HKS_OPCODE_CHECKTYPES || opcode == HKS_OPCODE_CHECKTYPE_D) {
            id = 0;
            if (success && convertLoadedProtoIdToNewId(prototypes, getPrototypeOperand(pc), id)) {
                success = 1;
                setPrototypeOperand(pc, id);
            } else {
                success = 0;
            }
        }
    }
    for (unsigned __int64 i = 0; i < method->children.size; ++i)
        success = success && updateStructBytecodes(method->children.data[i]);
    return success;
}

void CodeGenerator::onForNumericIteratorTyped(InternString *apInternString, InternString *apInternString2) {
    HksObjectType eHksObjectType = TNONE;
    const StructProto *pStructProto;
    resolveTypeDecoration(apInternString2, eHksObjectType, pStructProto);
    HksObjectType eHksObjectType2 = eHksObjectType;
    if (static_cast<unsigned int>(eHksObjectType2 + 1) > 1 && eHksObjectType2 != TNUMBER)
        signalError("Only 'number' is allowed as a type for numeric FOR iterator. Got '%s'", s_compilerTypeName[eHksObjectType2 + 2]);
    createLocalVariable(apInternString, 3, eHksObjectType2, pStructProto);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *lua_getlocal(lua_State *apLua_State, lua_Debug *apLua_Debug, int aiValue) {
    return hksi_lua_getlocal(apLua_State, apLua_Debug, aiValue);
}

int hksL_loadbuffer(lua_State *apLua_State, const HksCompilerSettings &arHksCompilerSettings, const char *apString,
                    unsigned __int64 aiValue, const char *apString2) {
    return hksi_hksL_loadbuffer(apLua_State, arHksCompilerSettings, apString, aiValue, apString2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline void GarbageCollector::markCClosure_resume(ResumeData_Entry *entry, unsigned __int64 depth) {
    VisitData_CClosure visitData;
    visitData.h2.m_prev = 0;
    visitData.m_data = entry->CClosure;
    markCClosure_common(entry->CClosure.m_cclosure, &visitData, depth);
}

void Parser::parseAssignment(const unsigned int numVariables) {
    m_acceptor->onAssignmentStart(numVariables);
    if (testNext(m_lexer, ',')) {
        m_acceptor->onAssignmentNextStart();
        int isCall;
        parsePrimaryExpression(isCall);
        if (m_numLevels + numVariables > 128)
            signalError("too many variables in an assignment");
        m_acceptor->onAssignmentNextEnd();
        parseAssignment(numVariables + 1);
    } else {
        m_acceptor->onAssignmentBodyStart();
        checkExpectedToken('=');
        const unsigned int count = parseExpressionList();
        m_acceptor->onAssignmentBodyEnd(count);
    }
    m_acceptor->onAssignmentEnd(numVariables);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

// Tail calls count as levels, although their records are gone.
int hksi_lua_getstack(lua_State *state, int level, lua_Debug *record) {
    record->currentline = -1;
    record->linedefined = -1;
    record->lastlinedefined = -1;
    record->namewhat = "";
    record->name = 0;
    record->what = 0;
    record->source = 0;
    record->nups = 0;
    record->nparams = 0;
    record->short_src[0] = '\0';
    record->callstack_level = -1;
    record->is_tail_call = -1;
    if (level < 0)
        return 0;
    for (int i = state->m_callStack.getLevel(); i >= 0; --i) {
        int depth = state->m_callStack.getTailCallDepth(i) + 1;
        if (level < depth) {
            record->callstack_level = i;
            record->is_tail_call = level > 0;
            return 1;
        }
        level -= depth;
    }
    return 0;
}

int hksi_luaL_loadbuffer(lua_State *apLua_State, const char *apString, unsigned __int64 aiValue, const char *apString2) {
    return hksi_hksL_loadbuffer(apLua_State, apLua_State->m_global->m_compilerSettings, apString, aiValue, apString2);
}

int luaL_loadbuffer(lua_State *apLua_State, const char *apString, unsigned __int64 aiValue, const char *apString2) {
    return hksi_luaL_loadbuffer(apLua_State, apString, aiValue, apString2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionBodystatStart(const int needsSelf, const unsigned int line) {
    new (m_fungenStack.getNextPlace()) FunctionGenerationState(m_state, this, buildFunctionName());
    m_fungenStack.increment();
    getTopFun().m_lineDefined = line;
    getTopFun().pushConstantsHash();
    if (needsSelf) {
        createLocalVariable("self", 0, TNONE, 0);
        updateBlockVars(1);
    }
}

void GarbageCollector::markCClosure_extend(cclosure *closure, VisitData_Header *previous, unsigned __int64 depth) {
    if (closure->isBlack())
        return;
    closure->setBlack();

    VisitData_CClosure visitData;
    visitData.h2.m_prev = previous;
    visitData.m_data.h.m_type = TCFUNCTION;
    visitData.m_data.m_cclosure = closure;
    visitData.m_data.m_upvalueIndex = closure->m_numUpvalues;
    decrementCheckIncrement(m_costs.m_markObject, &visitData.h2);
    checkDepth(depth, &visitData.h2);
    markCClosure_common(closure, &visitData, depth);
}

// Steps through the states of the pattern; the stack has the places to which it can go back.
static int match(rg_state *start, const char *string, unsigned __int64 index, unsigned __int64 length, RegexCapture *captures) {
    match_stack stack[100];
    int depth = 0;
    int retry = 0;
    unsigned __int64 anchored = static_cast<unsigned int>(start->value) & 2;
    rg_state * state = start->out0;
    state_type op = state->op;
    for (;;) {
        int failed = 0;
        switch (op) {
        case MATCH:
            if (anchored && op == MATCH && index != length)
                break;
            for (int i = depth; i != 0;)
                stack[--i].repeat->value = 0;
            return static_cast<int>(index);
        case BALANCE: {
            int nesting = 1;
            char open = static_cast<char>(state->r[0]);
            char close = static_cast<char>(state->r[1]);
            if (static_cast<unsigned char>(string[index]) != open)
                break;
            while (++index < length) {
                if (string[index] == close) {
                    if (nesting == 1) {
                        nesting = 0;
                        break;
                    }
                    --nesting;
                } else if (string[index] == open) {
                    ++nesting;
                }
            }
            failed = nesting;
            goto consume;
        }
        case STAR:
        case PLUS:
            if (state->value) {
                ++state->value;
            } else {
                state->value = 1;
                stack[depth].repeat = state;
                stack[depth++].index = index;
            }
            state = state->out1;
            op = state->op;
            continue;
        case MINUS:
            if (state->value) {
                stack[depth - 1].index = index;
                retry = 0;
                state = state->out0;
                op = state->op;
                continue;
            }
            state->value = 1;
        case QMARK:
            stack[depth].repeat = state;
            stack[depth++].index = index;
            state = state->out0;
            op = state->op;
            continue;
        case CAPTURE: {
            RegexCapture & capture = captures[static_cast<__int64>(state->value) - 1];
            unsigned __int64 size = capture.endp - capture.startp;
            if (index + size > length || memcmp(string + capture.startp, string + index, size))
                break;
            index += size;
            state = state->out0;
            op = state->op;
            continue;
        }
        case CAPTURE_START: {
            RegexCapture & capture = captures[static_cast<__int64>(state->value) - 1];
            capture.startp = static_cast<int>(index);
            capture.endp = -1;
            state = state->out0;
            op = state->op;
            continue;
        }
        case CAPTURE_END:
            captures[state->value - 1].endp = static_cast<int>(index);
            state = state->out0;
            op = state->op;
            continue;
        case RANGE:
            failed = !bitmap_test(state->r, static_cast<unsigned char>(string[index]));
            goto consume;
        case ALL:
            goto consume;
        default:
            failed = static_cast<unsigned char>(string[index]) != op;
        consume:
            if (!failed && index != length) {
                ++index;
                state = state->out0;
                op = state->op;
                continue;
            }
        }

        // Back to the last place where there was a choice.
        for (;;) {
            if (depth == 0)
                return -1;
            match_stack & last = stack[depth - 1];
            rg_state * repeat = last.repeat;
            if (repeat->op == STAR || repeat->op == PLUS) {
                index = last.index + repeat->value - 1;
                rg_state * next = repeat->out0;
                op = next->op;
                if (repeat->value == 1) {
                    repeat->value = 0;
                    --depth;
                } else {
                    --repeat->value;
                }
                state = next;
                break;
            }
            if (repeat->op == MINUS) {
                if (retry) {
                    retry = 0;
                    repeat->value = 0;
                    --depth;
                    continue;
                }
                state = repeat->out1;
                op = state->op;
                index = last.index;
                retry = 1;
            } else {
                state = repeat->out1;
                op = state->op;
                index = last.index;
                --depth;
            }
            break;
        }
    }
}

void CodeGenerator::onFunctionArgumentsStart() {
    getExpStack().increment();
}

void Parser::parseSimpleStatement() {
    m_acceptor->onSimpleStatementStart();
    int isCall = 0;
    parsePrimaryExpression(isCall);
    if (!isCall)
        parseAssignment(1);
    else
        m_acceptor->onSimpleStatementFuncall();
    m_acceptor->onSimpleStatementEnd();
}

HksObject HashTable::getNextHash(HksObject *key) const {
    const Node * node = findKeyPosition(key);
    if (node)
        return searchTableForNext(getNextIterNode(node), key);
    return NilValue;
}

void CodeGenerator::onFunctionArglistStart() {
    getTopFun().m_flags = 0;
    getTopFun().m_numParams = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_State *luaL_newstate() {
    HksStateSettings kHksStateSettings;
    return hks_newstate(kHksStateSettings);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionParam(InternString *apInternString) {
    createLocalVariable(apInternString, getTopFun().m_numParams, TNONE, 0);
    ++getTopFun().m_numParams;
}

void GarbageCollector::markCClosure_common(cclosure *closure, VisitData_CClosure *visitData, unsigned __int64 depth) {
    for (int index = visitData->m_data.m_upvalueIndex; index; --index) {
        visitData->m_data.m_upvalueIndex = index - 1;
        markTObject(closureGetUpValue(closure, index), &visitData->h2, depth - 1);
    }
    if (closure->m_name)
        markInternString(closure->m_name);
    if (closure->m_env)
        markTable_extend(closure->m_env, &visitData->h2, depth - 1);
}

void CodeGenerator::onFunctionParamVararg() {
    createLocalVariable("arg", getTopFun().m_numParams, TNONE, 0);
    ++getTopFun().m_numParams;
    getTopFun().m_flags = 7;
}

Method *BytecodeReader::getReadMethod() {
    return m_method;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_getstack(lua_State *apLua_State, int aiValue, lua_Debug *apLua_Debug) {
    return hksi_lua_getstack(apLua_State, aiValue, apLua_Debug);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Parser::parseSimpleExpression() {
    const CompilerToken & token = m_lexer->getCurrentToken();
    switch (token.getId()) {
    case TK_NUMBER:
        m_acceptor->onExpressionNumber(token.getNumber());
        break;
    case TK_64BIT_LITERAL:
    case TK_60BIT_LITERAL:
        m_acceptor->onExpressionIntLiteral(token.getIntLiteral(), token.getId());
        break;
    case TK_STRING:
        m_acceptor->onExpressionString(token.getStr());
        break;
    case TK_NIL:
        m_acceptor->onExpressionNil();
        break;
    case TK_TRUE:
        m_acceptor->onExpressionTrue();
        break;
    case TK_FALSE:
        m_acceptor->onExpressionFalse();
        break;
    case TK_DOTS:
        m_acceptor->onExpressionDots();
        break;
    case '{':
        parseConstructor();
        return;
    case TK_HMAKE:
        parseStructConstructor();
        return;
    case TK_FUNCTION:
        m_lexer->readToken();
        parseFunctionBody(0, m_lexer->getLineNumber());
        return;
    default: {
        int isCall;
        parsePrimaryExpression(isCall);
        return;
    }
    }
    m_lexer->readToken();
}

HksObject HashTable::searchTableForNext(Node *first, HksObject *key) const {
    if (m_hashPart && first) {
        for (Node * node = first; node; node = getNextIterNode(node)) {
            if (RegType(node->m_value) != TNIL) {
                *key = MakeObject(node->m_key);
                return node->m_value;
            }
        }
    }
    return NilValue;
}

void BytecodeReader::signalError(const char *apString) {
    hksi_lua_pushfstring(m_state, "%s: %s in precompiled chunk", m_chunkName, apString);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char * hksi_lua_getupvalue(lua_State *state, int index, int n) {
    HksObject * object = indexToHksObjectFast(state, index);
    int type = objectType(object);
    if (type == TCFUNCTION) {
        cclosure * closure = object->v.cClosure;
        if (!closureValidUpVIndex(closure, n))
            return 0;
        S_API_STACK_PUSH(state, *closureGetUpValue(closure, n));
        return "";
    }
    if (type == TIFUNCTION) {
        HksClosure * closure = object->v.closure;
        const Method * method = closure->m_method;
        if (n <= 0 || n > method->num_upvals)
            return 0;
        S_API_STACK_PUSH(state, *closureGetUpValue(closure, n - 1)->loc);
        if (method->m_debug && method->m_debug->upvalInfo.size)
            return method->m_debug->upvalInfo.data[n - 1]->getData();
        return "(*stripped)";
    }
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionArglistEnd() {
    updateBlockVars(getTopFun().m_numParams);
    getTopFun().m_numParams = getTopFun().m_numActiveLocals - (getTopFun().m_flags & VARARG_HASARG);
    growStack(getTopFun().m_numActiveLocals);
}

// The prototypes of the file are in the table at this place, by the numbers that they have there.
InternString * StructProto::getLoadedSlotName(lua_State *state, int storagePlace, const StructSlot *slot) {
    hksi_lua_pushlightuserdata(state, reinterpret_cast<void *>(static_cast<unsigned __int64>(slot->m_protoIndex)));
    hksi_lua_rawget(state, storagePlace);
    InternString * name = static_cast<const StructProto *>(hksi_lua_topointer(state, -1))->m_name;
    hksi_lua_pop(state, 1);
    return name;
}

LookaheadReader::LookaheadReader(lua_State *apLua_State, const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer) :
                                 m_state(apLua_State), m_reader(apValue), m_userData(apBuffer), m_read(1) {
    m_lastReadData = apValue(apLua_State, apBuffer, &m_lastReadSize);
}

void CodeGenerator::onFunctionArglistEmpty() {
    updateBlockVars(0);
    getTopFun().m_numParams = getTopFun().m_numActiveLocals - (getTopFun().m_flags & VARARG_HASARG);
    growStack(getTopFun().m_numActiveLocals);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static const luaL_Reg libraries[] = {
    {"", luaopen_base},
    {"io", luaopen_io},
    {"package", luaopen_package},
    {"string", luaopen_string},
    {"table", luaopen_table},
    {"struct", luaopen_struct},
    {"math", luaopen_math},
    {"debug", luaopen_debug},
    {"serialize", luaopen_serialize},
    {"profile", luaopen_profile},
    {"os", luaopen_os},
    {"havokscript", luaopen_hks},
    {0, 0},
};

void luaL_openlibs(lua_State * state) {
    for (int i = 0; libraries[i].name; ++i) {
        hks_pushnamedcclosure(state, libraries[i].f, 0, libraries[i].name, 0);
        lua_call(state, 0, 0);
    }
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

inline void GarbageCollector::markUpvalue(UpValue *upvalue, VisitData_Header *visitData, unsigned __int64 depth) {
    upvalue->setBlack();
    m_stepsLeft -= m_costs.m_markObject;
    markTObject(upvalue->loc, visitData, depth - 1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_pcall(lua_State *apLua_State, int aiValue, int aiValue2, int aiValue3) {
    return hksi_lua_pcall(apLua_State, aiValue, aiValue2, aiValue3);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// Gives the piece once more that was only looked at.
const char * LookaheadReader::reader(lua_State *state, void *data, unsigned __int64 *size) {
    LookaheadReader * reader = static_cast<LookaheadReader *>(data);
    if (!reader->m_read)
        reader->m_lastReadData = reader->m_reader(reader->m_state, reader->m_userData, &reader->m_lastReadSize);
    *size = reader->m_lastReadSize;
    const char * lastReadData = reader->m_lastReadData;
    reader->m_read = 0;
    return lastReadData;
}

void CodeGenerator::onFunctionArgumentsTable() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_lua_cpcall(lua_State *apLua_State, int (*apValue)(lua_State *), void *apBuffer) {
    hksi_hks_pushcclosure(apLua_State, apValue, 0, 0, 0, 0);
    HksObject *pTop = apLua_State->m_apistack.top;
    pTop->v.cClosure = static_cast<hks::cclosure *>(apBuffer);
    pTop->t = 2;
    apLua_State->m_apistack.top = &pTop[1];
    return hksi_lua_pcall(apLua_State, 1, 0, 0);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionArgumentsLiteral(InternString *apInternString) {
    initConstantStringExpression(getTopExp(), apInternString);
}

inline void GarbageCollector::markStruct_resume(ResumeData_Entry *entry, unsigned __int64 depth) {
    VisitData_StructInst visitData;
    visitData.h2.m_prev = 0;
    visitData.m_data = entry->StructInst;
    markStruct_common(entry->StructInst.m_struct, &visitData, depth);
}

// The metafield __persist is false for an object that must not be saved, or a function: this returns another one, which makes the object when it is loaded.
void Serializer::persistTop() {
    hksi_luaL_checkstack(m_state, 4, 0);
    unsigned __int64 reference = getReference();
    if (reference) {
        persistReference(reference);
        return;
    }

    hksi_lua_pushvalue(m_state, -1);
    hksi_lua_gettable(m_state, 1);
    if (hksi_lua_isnil(m_state, -1)) {
        hksi_lua_pop(m_state, 1);
    } else {
        int tag = SERIALIZER_PERMANENT;
        write(&tag, sizeof(tag));
        persistTop();
        hksi_lua_pop(m_state, 1);
        return;
    }

    if (hksi_luaL_getmetafield(m_state, -1, "__persist")) {
        int isBoolean = hksi_lua_isboolean(m_state, -1);
        if (isBoolean && !hksi_lua_toboolean(m_state, -1))
            hksi_luaL_error(m_state, "Error saving %s, it has a 'false' __persist value.", hksi_lua_typename(m_state, hksi_lua_type(m_state, -2)));
        if (hksi_lua_isfunction(m_state, -1)) {
            hksi_lua_pushvalue(m_state, -2);
            hksi_lua_call(m_state, 1, 1);
            int tag = SERIALIZER_CALL;
            write(&tag, sizeof(tag));
            persistTop();
            hksi_lua_pop(m_state, 1);
            tag = SERIALIZER_FENCE;
            write(&tag, sizeof(tag));
            return;
        }
        if (!isBoolean)
            hksi_luaL_error(m_state, "Unexpected type (%s) for __persist value.", hksi_lua_typename(m_state, hksi_lua_type(m_state, -1)));
        hksi_lua_pop(m_state, 1);
    }

    int type = hksi_lua_type(m_state, -1);
    write(&type, sizeof(type));
    switch (type) {
    case LUA_TNIL:
        persistNil();
        break;
    case LUA_TBOOLEAN:
        persistBoolean();
        break;
    case LUA_TLIGHTUSERDATA:
        persistLightUserData();
        break;
    case LUA_TNUMBER:
        persistNumber();
        break;
    case LUA_TSTRING:
        createPersistReference();
        persistString();
        break;
    case LUA_TTABLE:
        createPersistReference();
        persistTable();
        break;
    case LUA_TFUNCTION:
        persistFunction();
        break;
    case LUA_TUSERDATA:
        createPersistReference();
        persistUserdata();
        break;
    case LUA_TTHREAD:
        createPersistReference();
        persistThread();
        break;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_optinteger(lua_State *apLua_State, int aiValue, int aiValue2) {
    if (hksi_lua_isnone(apLua_State, aiValue) == 0 && hksi_lua_isnil(apLua_State, aiValue) == 0)
        return luaL_checkinteger(apLua_State, aiValue);
    return aiValue2;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionBodyStart() {
    unsigned int index = 0;
    for (HksDynamicVector<FunctionGenerationState::TypeInfo, 16, 2>::iterator it = getTopFun().m_localVarsTyping.getStartIterator(); it.getValue(); it.next())
        emitTypeCheck(*it.getValue(), index++);
    if (m_settings._isHksGlobalMemoTestingMode())
        appendCodeABC(HKS_OPCODE_RETURN, 0, 1, 0);
}

int LookaheadReader::hasNextByte() const {
    if (m_lastReadData && m_lastReadSize > 0)
        return 1;
    return 0;
}

void GarbageCollector::markStruct_extend(StructInst *instance, VisitData_Header *previous, unsigned __int64 depth) {
    if (instance->isBlack())
        return;
    instance->setBlack();

    VisitData_StructInst visitData;
    visitData.h2.m_prev = previous;
    visitData.m_data.h.m_type = TSTRUCT;
    visitData.m_data.m_struct = instance;
    visitData.m_data.m_slotIndex = 0;
    decrementCheckIncrement(m_costs.m_markObject, &visitData.h2);
    checkDepth(depth, &visitData.h2);
    markStruct_common(instance, &visitData, depth);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_cpcall(lua_State *apLua_State, int (*apValue)(lua_State *), void *apBuffer) {
    return hksi_lua_cpcall(apLua_State, apValue, apBuffer);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

char LookaheadReader::peekNextByte() const {
    return *m_lastReadData;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char * hksi_luaL_optlstring(lua_State *state, int narg, const char *def, unsigned __int64 *length) {
    if (hksi_lua_isnone(state, narg) || hksi_lua_isnil(state, narg)) {
        if (length && def)
            *length = strlen(def);
        return def;
    }
    return hksi_luaL_checklstring(state, narg, length);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

HksObject HashTable::getNextArray(HksObject *key) const {
    unsigned int index = objectType(key) == TNIL ? 0 : static_cast<int>(key->v.number);
    unsigned int size = m_arraySize;
    while (index < size && RegType(m_arrayPart[index]) == TNIL)
        ++index;
    if (index == size)
        return searchTableForNext(m_lastNode, key);
    key->t = TNUMBER;
    key->v.number = static_cast<float>(index + 1);
    return m_arrayPart[index];
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_lua_gc(lua_State *state, int operation, int data) {
    int result = 0;
    switch (operation) {
    case LUA_GCSTOP:
        state->m_global->m_collector.stop();
        break;
    case LUA_GCRESTART:
        state->m_global->m_collector.restart();
        break;
    case LUA_GCCOUNT:
        result = static_cast<int>(state->m_global->m_memory.getOccupiedMemory()) / 1024;
        break;
    case LUA_GCCOUNTB:
        result = static_cast<int>(state->m_global->m_memory.getOccupiedMemory()) % 1024;
        break;
    case LUA_GCSETPAUSE:
        result = state->m_global->m_collector.setPause(data);
        break;
    case LUA_GCSETSTEPMUL:
        result = state->m_global->m_collector.setStepMul(data);
        break;
    case LUA_GCCOLLECT:
        state->m_global->m_collector.stepNonIncremental(state, GC_CALL_USER);
        break;
    case LUA_GCSTEP:
        result = state->m_global->m_collector.stepIncremental(state, GC_CALL_USER, data);
        break;
    default:
        result = -1;
        break;
    }
    return result;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionArgumentsEnd(const unsigned int line) {
    ExpDescription & arguments = getExpStack().pop();
    ExpDescription & function = getExpStack().getTop();
    const int base = function.getInfo();
    int numArguments;
    if (hasMultipleReturn(arguments)) {
        numArguments = -1;
    } else {
        if (arguments.m_kind != VVOID)
            fixExpressionToNextRegister(arguments);
        numArguments = getTopFun().m_firstFreeReg - base - 1;
    }
    if (function.m_inferredType == TIFUNCTION)
        new (&function) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL_I, base, numArguments + 1, 2));
    else if (function.m_inferredType == TCFUNCTION)
        new (&function) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL_C, base, numArguments + 1, 2));
    else
        new (&function) ExpDescription(VCALL, appendCodeABC(HKS_OPCODE_CALL, base, numArguments + 1, 2));
    setLastInstructionLine(line);
    getTopFun().m_firstFreeReg = base + 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *luaL_optlstring(lua_State *apLua_State, int aiValue, const char *apString, unsigned __int64 *apValue) {
    return hksi_luaL_optlstring(apLua_State, aiValue, apString, apValue);
}

const char *lua_getupvalue(lua_State *apLua_State, int aiValue, int aiValue2) {
    return hksi_lua_getupvalue(apLua_State, aiValue, aiValue2);
}

float luaL_optnumber(lua_State *apLua_State, int aiValue, float afValue) {
    if (hksi_lua_isnone(apLua_State, aiValue) == 0 && hksi_lua_isnil(apLua_State, aiValue) == 0)
        return luaL_checknumber(apLua_State, aiValue);
    return afValue;
}

const char *hksi_lua_setlocal(lua_State *s, lua_Debug *ar, int n) {
    HksObject *top = s->m_apistack.top;
    if (static_cast<int>(top - s->m_apistack.base) < 1)
        return 0;
    const char *name = getlocal(s, ar, n);
    if (name) {
        HksObject kHksObject = top[-1];
        s->m_apistack.top = &top[-1];
        s->m_callStack.getBase(s, ar->callstack_level)[n - 1] = kHksObject;
    }
    return name;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Parser::parsePrimaryExpression(int &isCall) {
    m_acceptor->onPrimaryExpressionStart();
    parsePrefixExpression();
    for (;;) {
        switch (m_lexer->getCurrentToken().getId()) {
        case '.':
            parseField();
            isCall = 0;
            break;
        case '[':
            m_acceptor->onExpressionIndexStart();
            parseIndex();
            m_acceptor->onExpressionIndexEnd();
            isCall = 0;
            break;
        case ':': {
            m_lexer->readToken();
            checkCurrentToken(TK_NAME);
            InternString * name = m_lexer->getCurrentToken().getStr();
            m_lexer->readToken();
            m_acceptor->onSelfCall(name);
            parseFunctionArguments();
            isCall = 1;
            break;
        }
        case '(':
        case '{':
        case TK_STRING:
            m_acceptor->onFunctionCall();
            parseFunctionArguments();
            isCall = 1;
            break;
        default:
            m_acceptor->onPrimaryExpressionEnd();
            return;
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaopen_debug(lua_State *state) {
static const luaL_Reg debugFunctions[] = {
    {"getfenv", debug_getfenv},
    {"getinfo", debug_getinfo},
    {"getlocal", debug_getlocal},
    {"getmetatable", debug_getmetatable},
    {"getregistry", debug_getregistry},
    {"getupvalue", debug_getupvalue},
    {"setfenv", debug_setfenv},
    {"setlocal", debug_setlocal},
    {"setfname", debug_setfname},
    {"setmetatable", debug_setmetatable},
    {"setupvalue", debug_setupvalue},
    {"traceback", debug_traceback},
    {"c_breakpoint", debug_c_breakpoint},
    {"print", debug_print},
    {"inspect", debug_inspect},
    {0, 0},
};
    hksL_register(state, "debug", debugFunctions, 1);
    return 1;
}

char * hksi_luaL_prepbuffer(luaL_Buffer *buffer) {
    if (buffer->p != buffer->buffer)
        hksi_bufferToStack(buffer);
    return buffer->buffer;
}

const char *lua_setlocal(lua_State *apLua_State, lua_Debug *apLua_Debug, int aiValue) {
    return hksi_lua_setlocal(apLua_State, apLua_Debug, aiValue);
}

char *luaL_prepbuffer(luaL_Buffer *apLuaL_Buffer) {
    return hksi_luaL_prepbuffer(apLuaL_Buffer);
}

const char * hksi_lua_setupvalue(lua_State *state, int index, int n) {
    HksObject * object = indexToHksObjectFast(state, index);
    int type = objectType(object);
    if (type == TCFUNCTION) {
        cclosure * closure = object->v.cClosure;
        if (!closureValidUpVIndex(closure, n))
            return 0;
        HksObject * value = state->m_apistack.top - 1;
        closureSetUpValue(closure, n, value);
        GC_WRITE_BARRIER(state->m_global->m_collector, closure, value);
        state->m_apistack.top = value;
        return "";
    }
    if (type == TIFUNCTION) {
        HksClosure * closure = object->v.closure;
        const Method * method = closure->m_method;
        if (n <= 0 || n > method->num_upvals)
            return 0;
        UpValue * upvalue = closureGetUpValue(closure, n - 1);
        *upvalue->loc = S_API_STACK_POP(state);
        GC_WRITE_BARRIER(state->m_global->m_collector, upvalue, upvalue->loc);
        if (method->m_debug && method->m_debug->upvalInfo.size)
            return method->m_debug->upvalInfo.data[n - 1]->getData();
        return "(*stripped)";
    }
    return 0;
}

int lua_gc(lua_State *apLua_State, int aiValue, int aiValue2) {
    return hksi_lua_gc(apLua_State, aiValue, aiValue2);
}

inline int stateGetStackPosition(lua_State *state, int index) {
    if (index > LUA_REGISTRYINDEX && index <= 0)
        return hksi_lua_gettop(state) + 1 + index;
    return index;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// Strings are never removed from weak tables, so they are marked.
void GarbageCollector::markWeakTable(HashTable *table, VisitData_Table *visitData, unsigned __int64 depth) {
    const int markKeys = !(visitData->m_data.m_weakness & 2);
    const int markValues = !(visitData->m_data.m_weakness & 1);

    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    const unsigned int arraySize = table->getArraySize();
    while (arrayIndex < arraySize) {
        const HksObject & object = static_cast<const HksObject *>(table->getArrayPart())[arrayIndex];
        if (markValues || RegType(object) == TSTRING)
            markTRegister(object, &visitData->h2, depth - 1);
        ++arrayIndex;
        visitData->m_data.m_arrayIndex = arrayIndex;
    }

    const unsigned int hashSize = table->getHashSize();
    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    HashTable::Node * nodes = table->getHashPart();
    while (hashIndex < hashSize) {
        HashTable::Node & node = nodes[hashIndex];
        if (node.isValidNode()) {
            if (markKeys || node.getKeyTypeOfValidNode() == TSTRING)
                markTRegister(node.getKeyOfValidNode(), &visitData->h2, depth - 1);
            if (markValues || node.getValTypeOfValidNode() == TSTRING)
                markTRegister(node.getValueOfValidNode(), &visitData->h2, depth - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_hks_dump(lua_State *state, lua_Writer writer, void *data, HksBytecodeStrippingLevel strippingLevel) {
    int result = 1;
    if (hksi_lua_isfunction(state, -1) && !hksi_lua_iscfunction(state, -1)) {
        const Method * method = state->m_apistack.top[-1].v.closure->m_method;
        BytecodeWriter bytecodeWriter(state, writer, data, strippingLevel, static_cast<BytecodeWriter *>(state->m_global->m_collector.m_bytecodeWriter));
        state->m_global->m_collector.m_bytecodeWriter = &bytecodeWriter;
        result = bytecodeWriter.dumpFunction(method);
        state->m_global->m_collector.m_bytecodeWriter = bytecodeWriter.getGcPrev();
    }
    return result;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

const char *CompilerLexer::getSourceName() const {
    return m_sourceName;
}

unsigned int CompilerLexer::getLineNumber() const {
    return m_lineNumber;
}

const HksCharacterBuffer &CompilerLexer::getCurrentTokBuffer() const {
    return m_currentBuffer;
}

unsigned int Parser::resolveUnOperator(const CompilerToken &arCompilerToken) const {
    if (arCompilerToken.getId() != 35) {
        if (arCompilerToken.getId() != 45) {
            unsigned int uiValue = 1;
            if (arCompilerToken.getId() != 0x40000E)
                uiValue = 3;
            return uiValue;
        }
        return 0;
    }
    return 2;
}

void CompilerLexer::setTextMode(CompilerLexer::TextModes aeTextModes) {
    m_textMode = aeTextModes;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

// The second entry begins a list of the free entries: each of them has the number of the next one.
int hksi_luaL_ref(lua_State *state, int index) {
    if (hksi_lua_isnil(state, -1)) {
        hksi_lua_pop(state, 1);
        return LUA_REFNIL;
    }
    const HksObject * table = indexToHksObjectFast(state, index);
    HksObject first = hks_obj_rawget_array(state, table, 2);
    int reference = RegType(first) == TLIGHTUSERDATA ? static_cast<int>(reinterpret_cast<__int64>(RegPointer(first))) : hks_obj_markUsedForReffing(state, table);
    if (reference == 0) {
        reference = static_cast<int>(hksi_lua_rawlength(state, index));
    } else {
        if (index > LUA_REGISTRYINDEX && index <= 0)
            index = hksi_lua_gettop(state) + index + 1;
        void * next = hksi_lua_rawget_array_lud(state, index, reference + 1);
        hksi_lua_rawset_array_lud(state, index, 2, next);
    }
    hksi_lua_rawset_array(state, index, reference + 1);
    return reference + 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

unsigned int Parser::resolveBinOperator(const CompilerToken &token) const {
    switch (token.getId()) {
    case '+':
        return OPR_ADD;
    case '-':
        return OPR_SUB;
    case '*':
        return OPR_MUL;
    case '/':
        return OPR_DIV;
    case '%':
        return OPR_MOD;
    case '^':
        return OPR_POW;
    case TK_CONCAT:
        return OPR_CONCAT;
    case TK_NE:
        return OPR_NE;
    case TK_EQ:
        return OPR_EQ;
    case '<':
        return OPR_LT;
    case TK_LE:
        return OPR_LE;
    case '>':
        return OPR_GT;
    case TK_GE:
        return OPR_GE;
    case TK_AND:
        return OPR_AND;
    case TK_OR:
        return OPR_OR;
    default:
        return OPR_NOBINOPR;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_dump(lua_State *apLua_State, int (*apValue)(lua_State *, const void *, unsigned __int64, void *), void *apBuffer,
             HksBytecodeStrippingLevel aeHksBytecodeStrippingLevel) {
    return hksi_hks_dump(apLua_State, apValue, apBuffer, aeHksBytecodeStrippingLevel);
}

int hksi_lua_dump(lua_State *apLua_State, int (*apValue)(lua_State *, const void *, unsigned __int64, void *), void *apBuffer) {
    return hksi_hks_dump(apLua_State, apValue, apBuffer, HKS_BYTECODE_STRIPPING_NONE);
}

void hks_persist(lua_State *state, int (*writer)(lua_State *, const void *, unsigned __int64, void *), void *data) {
    Serializer serializer(state, writer, data);
    serializer.persist();
}

int lua_dump(lua_State *apLua_State, int (*apValue)(lua_State *, const void *, unsigned __int64, void *), void *apBuffer) {
    return hksi_hks_dump(apLua_State, apValue, apBuffer, HKS_BYTECODE_STRIPPING_NONE);
}

void hks_unpersist(lua_State *state, const char * (*reader)(lua_State *, void *, unsigned __int64 *), void *data) {
    Serializer serializer(state, reader, data);
    serializer.unpersist();
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks { namespace StructUtil {

const StructProto * findProto(lua_State *state, InternString *name) {
    HksObject proto = state->m_global->m_structProtoByName->getByString(MakePointer(name, TSTRING));
    if (objectType(&proto) == TUSERDATA)
        return static_cast<const StructProto *>(proto.v.userData->getData());
    return 0;
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal { namespace hks {

__forceinline void GarbageCollector::markTable_resume(ResumeData_Entry *entry, unsigned __int64 depth) {
    VisitData_Table visitData;
    visitData.h2.m_prev = 0;
    visitData.m_data = entry->HashTable;
    hks::HashTable * table = entry->HashTable.m_table;
    if (entry->HashTable.m_weakness)
        markWeakTable(table, &visitData, depth - 1);
    else
        markTable_common(table, &visitData, depth);
}

void CodeGenerator::onFunctionBodyEnd() {
    unsigned int uiCurrentLine = m_stateInterface->getCurrentLine();
    getTopFun().m_lastLineDefined = uiCurrentLine;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *lua_setupvalue(lua_State *apLua_State, int aiValue, int aiValue2) {
    return hksi_lua_setupvalue(apLua_State, aiValue, aiValue2);
}

int hksi_hks_load(lua_State *apLua_State, const HksCompilerSettings &arHksCompilerSettings,
                  const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer, const char *apString) {
    return hks::Compiler(apLua_State, arHksCompilerSettings, apValue, apBuffer, apString ? apString : "?");
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// An expression whose operators bind more strongly than the limit. Returns the operator that does not.
unsigned int Parser::parseSubexpression(int limit) {
    enterLevel();
    m_acceptor->onSubexpressionStart();
    const unsigned int unary = resolveUnOperator(m_lexer->getCurrentToken());
    if (unary != OPR_NOUNOPR) {
        m_acceptor->onUnaryOperatorStart(unary);
        m_lexer->readToken();
        parseSubexpression(c_unaryPriority);
        m_acceptor->onUnaryOperatorEnd(unary);
    } else {
        parseSimpleExpression();
    }
    unsigned int binary = resolveBinOperator(m_lexer->getCurrentToken());
    while (binary != OPR_NOBINOPR && c_opPriority[binary].left > limit) {
        m_lexer->readToken();
        m_acceptor->onInfixOperatorStart(binary);
        const unsigned int next = parseSubexpression(c_opPriority[binary].right);
        m_acceptor->onInfixOperatorEnd(binary);
        binary = next;
    }
    m_acceptor->onSubexpressionEnd();
    leaveLevel();
    return binary;
}

// The function becomes a child of the one around it, which makes a closure of it. Two kinds of data words follow the instruction: locals and upvalues.
void CodeGenerator::onFunctionBodystatEnd() {
    closeFunction();
    FunctionGenerationState & function = m_fungenStack.getTop();
    FunctionGenerationState & parent = m_fungenStack[m_fungenStack.getSize() - 2];
    parent.m_childMethods.push(function.m_method);
    m_fungenStack.decrement();
    new (&getTopExp()) ExpDescription(VRELOCABLE, static_cast<int>(appendCodeABx(HKS_OPCODE_CLOSURE, 0, parent.m_childMethods.getSize() - 1)), TIFUNCTION, 0);
    for (HksDynamicVector<UpvalueDescription, 8, 2>::iterator it = function.m_upvalues.getStartIterator(); it.getValue(); it.next()) {
        if (it.getValue()->m_isLocal)
            appendCodeABx(HKS_OPCODE_DATA, 1, it.getValue()->m_index);
        else
            appendCodeABx(HKS_OPCODE_DATA, 2, it.getValue()->m_index);
    }
    function.popConstantsHash();
    function.~FunctionGenerationState();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace StructUtil {

const StructProto *findProto(lua_State *apLua_State, unsigned int auiValue) {
    return apLua_State->m_global->m_protoList.m_protoList[auiValue + -1];
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal {

void hksi_hks_profile(lua_State *apLua_State, int aiValue) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::markTable_extend(HashTable *table, VisitData_Header *previous, unsigned __int64 depth) {
    if (table->isBlack())
        return;
    int weakness = getTableWeakness(m_mainState, table);

    VisitData_Table visitData;
    visitData.h2.m_prev = previous;
    visitData.m_data.h.m_type = TTABLE;
    visitData.m_data.m_table = table;
    visitData.m_data.m_arrayIndex = 0;
    visitData.m_data.m_hashIndex = 0;
    visitData.m_data.m_weakness = weakness;
    if (weakness)
        pushWeakTable(table, weakness);

    table->setBlack();
    Metatable * metatable = table->m_meta;
    if (metatable) {
        if (metatable->isStruct())
            markStruct_extend(metatable->toStruct(), &visitData.h2, depth - 1);
        else
            markTable_extend(metatable->toTable(), &visitData.h2, depth - 1);
    }

    decrementCheckIncrement(m_costs.m_markObject, &visitData.h2);
    checkDepth(depth, &visitData.h2);
    if (weakness)
        markWeakTable(table, &visitData, depth - 1);
    else
        markTable_common(table, &visitData, depth);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace StructUtil {

const StructProto *findProtoSafe(lua_State *apLua_State, unsigned int auiValue) {
    if (auiValue != 0 && auiValue <= apLua_State->m_global->m_protoList.m_protoSize)
        return apLua_State->m_global->m_protoList.m_protoList[auiValue + -1];
    return 0;
}

int canAddAnotherProto(lua_State *apLua_State) {
    return static_cast<unsigned short>(apLua_State->m_global->m_protoList.m_protoSize + 1) < 1024 ? 1 : 0;
}

const StructProto * newStructProto(lua_State *state, const StructProto *source) {
    unsigned short index = state->m_global->m_protoList.m_protoSize + 1;
    if (index >= 1024)
        hksi_luaL_error(state, "Too many structures defined.");

    hksi_lua_checkstack(state, 3);
    HksObject table;
    table.v.table = state->m_global->m_structProtoByName;
    table.t = TTABLE;
    S_API_STACK_PUSH(state, table);
    HksObject name;
    name.v.str = source->getName();
    name.t = TSTRING;
    S_API_STACK_PUSH(state, name);
    unsigned __int64 size = source->getProtoAllocSize();
    StructProto * proto = static_cast<StructProto *>(hksi_lua_newuserdata(state, size));
    memcpy(proto, source, size);
    hks_obj_settable(state, state->m_apistack.top - 3, state->m_apistack.top - 2, state->m_apistack.top - 1);
    HksObject *& top = state->m_apistack.top;
    top -= 3;

    if (state->m_global->m_protoList.m_protoAllocSize == state->m_global->m_protoList.m_protoSize) {
        StructProto ** list = static_cast<StructProto **>(getMemoryNoHeader(state, sizeof(StructProto *) * (state->m_global->m_protoList.m_protoAllocSize * 2), Alloc_Struct_Proto_List));
        memcpy(list, state->m_global->m_protoList.m_protoList, state->m_global->m_protoList.m_protoAllocSize * sizeof(StructProto *));
        freeMemoryNoHeader(state, state->m_global->m_protoList.m_protoList, state->m_global->m_protoList.m_protoAllocSize * sizeof(StructProto *), Alloc_Struct_Proto_List);
        state->m_global->m_protoList.m_protoAllocSize = state->m_global->m_protoList.m_protoAllocSize * 2;
        state->m_global->m_protoList.m_protoList = list;
    }
    proto->setIndex(index);
    state->m_global->m_protoList.m_protoList[state->m_global->m_protoList.m_protoSize] = proto;
    ++state->m_global->m_protoList.m_protoSize;

    // A slot that holds the structure itself got a number of its own while the index was not known.
    for (unsigned char i = 0; i < proto->getSlotsSize(); ++i) {
        if (proto->getSlot(i)->getProtoIndex() == 1023)
            proto->getSlotMaleable(i)->setProtoIndex(index);
    }
    return proto;
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionArgumentsEmpty() {
    getTopExp().m_kind = VVOID;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_ref(lua_State *apLua_State, int aiValue) {
    return hksi_luaL_ref(apLua_State, aiValue);
}

int hks_load(lua_State *apLua_State, const HksCompilerSettings &arHksCompilerSettings,
             const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer, const char *apString) {
    return hksi_hks_load(apLua_State, arHksCompilerSettings, apValue, apBuffer, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Parser::parseExpression() {
    m_acceptor->onExpressionStart();
    parseSubexpression(0);
    m_acceptor->onExpressionEnd();
}

void CodeGenerator::onFunctionArgumentsListStart() { new (&getTopFun().m_expListStack.increment()) FunctionGenerationState::ExpListEntry(m_state); }

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_unref(lua_State *state, int index, int ref) {
    if (ref < 0)
        return;
    index = stateGetStackPosition(state, index);
    void * next = hksi_lua_rawget_array_lud(state, index, 2);
    hksi_lua_rawset_array_lud(state, index, ref, next);
    hksi_lua_rawset_array_lud(state, index, 2, reinterpret_cast<void *>(static_cast<__int64>(ref - 1)));
}

int hksi_lua_load(lua_State *apLua_State, const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer,
                  const char *apString) {
    return hksi_hks_load(apLua_State, apLua_State->m_global->m_compilerSettings, apValue, apBuffer, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionArgumentsListEnd() {
    updateReturnCount(getTopExp(), -1);
    getTopFun().m_expListStack.destructDecrement();
}

void Parser::parseSingleExpression() {
    m_acceptor->onSingleExpressionStart();
    parseExpression();
    m_acceptor->onSingleExpressionEnd();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_load(lua_State *apLua_State, const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer,
             const char *apString) {
    return hksi_lua_load(apLua_State, apValue, apBuffer, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionCall() {
    fixExpressionToNextRegister(getTopExp());
}

// True if nothing may follow the statement in its block.
int Parser::parseStatement() {
    const unsigned int line = m_lexer->getLineNumber();
    switch (m_lexer->getCurrentToken().getId()) {
    case TK_IF:
        parseIf(line);
        return 0;
    case TK_WHILE:
        parseWhile(line);
        return 0;
    case TK_DO:
        m_lexer->readToken();
        parseBlock();
        checkExectedClosing(TK_DO, TK_END, line);
        return 0;
    case TK_FOR:
        parseFor(line);
        return 0;
    case TK_REPEAT:
        parseRepeat(line);
        return 0;
    case TK_FUNCTION:
        parseFunction(line);
        return 0;
    case TK_LOCAL:
        m_lexer->readToken();
        if (m_lexer->getCurrentToken() == TK_FUNCTION)
            parseLocalFunction();
        else
            parseLocalDefinition();
        return 0;
    case TK_RETURN:
        parseReturn();
        return 1;
    case TK_BREAK:
        m_lexer->readToken();
        parseBreak();
        return 1;
    case TK_HSTRUCTURE:
        m_lexer->readToken();
        parseDefstruct();
        return 0;
    default:
        parseSimpleStatement();
        return 0;
    }
}

void CodeGenerator::onBreak() {
    HksDynamicVector<BlockState, 16, 2>::iterator it = getTopFun().m_localBlocks.getEndIterator();
    int hasUpvals = 0;
    while (it.getValue() && !it.getValue()->m_isBreakable) {
        hasUpvals |= it.getValue()->m_hasUpvals;
        it.prev();
    }
    BlockState * block = it.getValue();
    if (!block) {
        signalError("Break instruction not allowed: no enclosing loop to break.");
        return;
    }
    if (hasUpvals)
        appendCodeABC(HKS_OPCODE_CLOSE, block->m_numActVars, 0, 0);
    concatJumpLists(block->m_breakList, appendCodeJump());
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_hks_pushnamedcclosure(lua_State *apLua_State, int (*apValue)(lua_State *), int aiValue, const char *apString, int aiValue2) {
    hksi_hks_pushcclosure(apLua_State, apValue, aiValue, apString, 0, aiValue2);
}

void hks_pushnamedcclosure(lua_State *apLua_State, int (*apValue)(lua_State *), int aiValue, const char *apString, int aiValue2) {
    hksi_hks_pushnamedcclosure(apLua_State, apValue, aiValue, apString, aiValue2);
}

void luaL_unref(lua_State *apLua_State, int aiValue, int aiValue2) {
    hksi_luaL_unref(apLua_State, aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::markTable_common(HashTable *table, VisitData_Table *visitData, unsigned __int64 depth) {
    unsigned int arrayIndex = visitData->m_data.m_arrayIndex;
    unsigned int arraySize = table->getArraySize();
    while (arrayIndex < arraySize) {
        markTRegister(table->getArray(arrayIndex), &visitData->h2, depth - 1);
        visitData->m_data.m_arrayIndex = ++arrayIndex;
    }

    unsigned int hashIndex = visitData->m_data.m_hashIndex;
    unsigned int hashSize = table->getHashSize();
    HashTable::Node * nodes = table->getHashPart();
    while (hashIndex < hashSize) {
        HashTable::Node & node = nodes[hashIndex];
        if (node.isValidNode()) {
            markTRegister(node.getKeyOfValidNode(), &visitData->h2, depth - 1);
            markTRegister(node.getValueOfValidNode(), &visitData->h2, depth - 1);
        }
        ++hashIndex;
        visitData->m_data.m_hashIndex = hashIndex;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_hks_pushcclosure(lua_State *state, lua_CFunction function, int numUpvalues, const char *name, int isHksFunction, int treatAsFunction) {
    HksObject object = MakePointer(cclosure::Create(state, function, numUpvalues, isHksFunction, treatAsFunction), TCFUNCTION);
    hksi_lua_pop(state, numUpvalues);
    S_API_STACK_PUSH(state, object);
    if (name)
        hksi_hks_setfname(state, name);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int rg_find(rg_state *start, const char *string, unsigned __int64 index, const unsigned __int64 length, unsigned __int64 *first, unsigned __int64 *last, RegexCapture *captures) {
    unsigned __int64 limit = 0x7fffffff;
    if (start->value & 1)
        limit = index;
    for (unsigned __int64 i = index; i <= length; ++i) {
        if (i > limit)
            break;
        int result = match(start, string, i, length, captures);
        __int64 end = result;
        if (result != -1) {
            *first = i;
            *last = end;
            return 1;
        }
    }
    return 0;
}

void CodeGenerator::onReturnEmpty() {
    appendReturn(0, 0);
}

void CodeGenerator::onReturnListStart() {
    getExpStack().increment();
    new (&getTopFun().m_expListStack.increment()) FunctionGenerationState::ExpListEntry(m_state);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace StructUtil {

static __forceinline StructInst * allocateInstance(lua_State *state, const StructProto *proto) {
    unsigned __int64 size = proto->getInstanceAllocSize();
    StructInst * instance = new (getMemory(state, size, Alloc_Struct_Instance)) StructInst(proto);
    memset(instance + 1, 0, size - sizeof(StructInst));
    return instance;
}

StructInst * newInstance(lua_State * state, const StructProto * proto) { return allocateInstance(state, proto); }

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal { namespace hks {

void CodeGenerator::onReturnListEnd(const unsigned int numExpressions) {
    ExpDescription & last = getTopExp();
    unsigned int first;
    unsigned int count = numExpressions;
    if (hasMultipleReturn(last)) {
        updateReturnCount(last, -1);
        if (last.m_kind == VCALL && numExpressions == 1) {
            unsigned int & instruction = getTopFunInst(last.getInfo());
            getTopFunInst(last.getInfo()) = SET_INSN_OPCODE(instruction, HKS_OPCODE_TAILCALL);
        }
        first = getTopFun().m_numActiveLocals;
        count = -1;
    } else if (numExpressions == 1) {
        first = fixExpressionToAnyRegister(last);
    } else {
        fixExpressionToNextRegister(last);
        first = getTopFun().m_numActiveLocals;
    }
    appendReturn(first, count);
    getExpStack().decrement();
    getTopFun().m_expListStack.destructDecrement();
}

void GarbageCollector::pushWeakTable(HashTable *table, int weakness) {
    int index = m_weakStack.m_numEntries;
    int size = m_weakStack.m_numAllocated;
    m_weakStack.m_numEntries = index + 1;
    if (m_weakStack.m_numEntries > size) {
        int newSize = size * 2;
        WeakStack_Entry * storage;
        while ((storage = static_cast<WeakStack_Entry *>(m_memory->allocateNoHeader(newSize * sizeof(WeakStack_Entry), Alloc_GC_WeakStack))) == 0)
            OutOfMemoryError(m_mainState, newSize * sizeof(WeakStack_Entry));
        memcpy(storage, m_weakStack.m_storage, index * sizeof(WeakStack_Entry));
        freeMemoryNoHeader(m_mainState, m_weakStack.m_storage, size * sizeof(WeakStack_Entry), Alloc_GC_WeakStack);
        m_weakStack.m_storage = storage;
        m_weakStack.m_numAllocated = newSize;
    }
    WeakStack_Entry * entry = &m_weakStack.m_storage[index];
    entry->m_table = table;
    entry->m_weakness = weakness;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace StructUtil {

StructInst * newInstance(lua_State *state, const StructProto *proto, unsigned int arraySize, unsigned int hashSize) {
    if (arraySize == 0 && hashSize == 0)
        return newInstance(state, proto);
    if (!proto->hasBacking())
        hksi_luaL_error(state, "Attempt to create a struct instance with a backing table, which isn't enabled in the prototype.");
    HashTable * table = HashTable::Create(state, arraySize, hashSize);
    state->m_global->m_collector.saveValue(table);
    StructInst * instance = allocateInstance(state, proto);
    instance->setBackTable(table);
    state->m_global->m_collector.clearValue();
    return instance;
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal {

void hks_profile(lua_State *apLua_State, int aiValue) {}

void hks_pushcclosure(lua_State *apLua_State, int (*apValue)(lua_State *), int aiValue, const char *apString, int aiValue2, int aiValue3) {
    hksi_hks_pushcclosure(apLua_State, apValue, aiValue, apString, aiValue2, aiValue3);
}

const char * hksi_lua_pushfstring(lua_State *state, const char *format, ...) {
    va_list args;
    va_start(args, format);
    const char * string = hksi_lua_pushvfstring(state, format, args);
    va_end(args);
    return string;
}

void hksi_hks_tick(lua_State *apLua_State) {}

const char * lua_pushfstring(lua_State *state, const char *format, ...) {
    va_list args;
    va_start(args, format);
    const char * string = hksi_lua_pushvfstring(state, format, args);
    va_end(args);
    return string;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onLocalDefStart() {
    getExpStack().increment();
    getTopFun().m_localsLHSCount = 0;
}

void CodeGenerator::onLocalDefined(InternString *name) {
    createLocalVariable(name, getTopFun().m_localsLHSCount, TNONE, 0);
    ++getTopFun().m_localsLHSCount;
    getTopFun().m_assignmentLHSTypes.increment() = FunctionGenerationState::TypeInfo();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaI_openlib(lua_State *state, const char *libraryName, const luaL_Reg *functions, int numUpvalues) { hksI_openlib(state, libraryName, functions, numUpvalues, 0); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

__forceinline ResumeData_Entry * GarbageCollector::pushVisitStack(int count) {
    int index = m_resumeStack.m_numEntries;
    int size = m_resumeStack.m_numAllocated;
    m_resumeStack.m_numEntries = index + count;
    if (m_resumeStack.m_numEntries > size) {
        int newSize = m_resumeStack.m_numEntries + 8;
        void * storage;
        while ((storage = m_memory->allocateNoHeader(newSize * sizeof(ResumeData_Entry), Alloc_GC_VisitStack)) == 0)
            OutOfMemoryError(m_mainState, newSize * sizeof(ResumeData_Entry));
        memcpy(storage, m_resumeStack.m_storage, index * sizeof(ResumeData_Entry));
        freeMemoryNoHeader(m_mainState, m_resumeStack.m_storage, size * sizeof(ResumeData_Entry), Alloc_GC_VisitStack);
        m_resumeStack.m_storage = static_cast<ResumeData_Entry *>(storage);
        m_resumeStack.m_numAllocated = newSize;
    }
    return &m_resumeStack.m_storage[index];
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace StructUtil {

HksObjectType resolveType(InternString *name) {
    unsigned __int64 index = 0;
    const char * string = name->getData();
    for (; index < 15; ++index) {
        if (strcmp(s_compilerTypeName[index], string) == 0)
            return static_cast<HksObjectType>(index - 2);
    }
    return TNONE;
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal {

void luaL_register(lua_State *state, const char *libraryName, const luaL_Reg *functions) { hksI_openlib(state, libraryName, functions, 0, 0); }

void hksL_register(lua_State *state, const char *libraryName, const luaL_Reg *functions, int isHksFunction) { hksI_openlib(state, libraryName, functions, 0, isHksFunction); }

const char * hksi_lua_pushvfstring(lua_State *state, const char *format, char *args) {
    char buffer[512];
    int length = hkss_stringPrintVector(buffer, sizeof(buffer), format, args);
    InternString * string = state->m_global->m_stringTable.intern(state, buffer, length);
    S_API_STACK_PUSH(state, MakeString(string));
    return string->getData();
}

const char *hksi_luaL_typename(lua_State *apLua_State, int aiValue) {
    return hksi_lua_typename(apLua_State, hksi_lua_type(apLua_State, aiValue));
}

void hks_tick(lua_State *apLua_State) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks { namespace StructUtil {

void throwTypeError(lua_State *state, HksObjectType expected, const StructProto *expectedProto, HksObjectType actual, const StructProto *actualProto, const char *format, va_list arguments) {
    if (expected == TNIL || actual == TNIL)
        return;
    char extra[512];
    unsigned __int64 length;
    if (expected == actual) {
        if (expected != TSTRUCT || expectedProto == actualProto)
            return;
        length = hkss_stringPrint(extra, sizeof(extra), " (expected instance of '%s'", expectedProto->getName()->getData());
    } else if (expected == TSTRUCT) {
        length = hkss_stringPrint(extra, sizeof(extra), " (expected instance of '%s'", expectedProto->getName()->getData());
    } else {
        length = hkss_stringPrint(extra, sizeof(extra), " (expected '%s'", getCompilerTypeName(expected));
    }
    char * end = extra + sizeof(extra);
    char * place = extra + length;
    if (actual == TSTRUCT)
        hkss_stringPrint(place, end - place, ", but got instance of '%s')", actualProto->getName()->getData());
    else
        hkss_stringPrint(place, end - place, ", but got '%s')", getCompilerTypeName(actual));
    hksi_prepareLError(state, format, extra, arguments);
    hksi_hks_error(state, LUA_ERRRUN);
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal {

const char *luaL_typename(lua_State *apLua_State, int aiValue) {
    return hksi_luaL_typename(apLua_State, aiValue);
}

// The function is on the top of the stack and goes away.
void hksi_hks_setfname(lua_State *state, const char *name) {
    hksi_lua_pushstring(state, name);
    HksObject string = state->m_apistack.top[-1];
    HksObject function = state->m_apistack.top[-2];
    if (hksi_lua_iscfunction(state, -2)) {
        function.v.cClosure->m_name = string.v.str;
        GC_WRITE_BARRIER(state->m_global->m_collector, function.v.cClosure, &string);
    } else {
        function.v.closure->m_method->setName(state->m_global->m_collector, string);
    }
    hksi_lua_pop(state, 1);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

HashTable::Node * HashTable::findFreePlace() {
    while (m_freeNode > m_hashPart) {
        --m_freeNode;
        if (m_freeNode->getKeyType() == TNIL)
            return m_freeNode;
    }
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_luaL_typerror(lua_State *apLua_State, int aiValue, const char *apString) {
    return hksi_luaL_argerror(apLua_State, aiValue, hksi_lua_pushfstring(apLua_State, "%s expected, got %s", apString,
        hksi_luaL_typename(apLua_State, aiValue)));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Parser::parseChunk() {
    enterLevel();
    int isLast = 0;
    while (!isLast && !isFollowBlock()) {
        m_acceptor->onStatementStart();
        isLast = parseStatement();
        skipOptionalToken(';');
        m_acceptor->onStatementEnd();
    }
    leaveLevel();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *lua_pushvfstring(lua_State *apLua_State, const char *apString, char *apString2) {
    return hksi_lua_pushvfstring(apLua_State, apString, apString2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onLocalDefAssignmentEnd(unsigned int auiValue) {
    m_assignmentNumExpressions = auiValue;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_typerror(lua_State *apLua_State, int aiValue, const char *apString) {
    return hksi_luaL_typerror(apLua_State, aiValue, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::saveTableValue(const HksObject *apHksObject) {
    if (!m_jumpPoint)
        m_safeTableValue = *apHksObject;
}

void CodeGenerator::onLocalDefNoAssignment() {
    getTopExp().m_kind = VVOID;
    m_assignmentNumExpressions = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *hksi_lua_typename(lua_State *apLua_State, int aiValue) {
    return hks::TypeName[aiValue + 1];
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

HashTable::Node * HashTable::findKeyPosition(const HksObject *key) const {
    if (getHashSize() == 0)
        return 0;
    switch (objectType(key)) {
    case TNIL:
        return 0;
    case TNUMBER: {
        int integer;
        if (hks_getIntegerValue(key->v.number, integer))
            return findKeyIntegerPosition(integer);
        break;
    }
    case TSTRING:
        return findKeyStringPosition(key->v.str);
    }
    const Node * node = &m_hashPart[HASH_HKS_OBJECT(m_mask, key)];
    do {
        if (RegType(node->m_key) == RegType(*key) && Equal(node->m_key, *key))
            return const_cast<Node *>(node);
        node = getNextNodeInChain(node);
    } while (node);
    return 0;
}

void CodeGenerator::onLocalDefEnd() {
    fixExpressionForAssignment(getTopFun().m_localsLHSCount, m_assignmentNumExpressions);
    updateBlockVars(getTopFun().m_localsLHSCount);
    getExpStack().decrement();
    getTopFun().m_assignmentLHSTypes.reset();
    if (m_assignmentNumExpressions)
        getTopFun().m_expListStack.destructDecrement();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_luaL_where(lua_State *state, int level) {
    lua_Debug debug;
    if (hksi_lua_getstack(state, level, &debug)) {
        hksi_lua_getinfo(state, "Sl", &debug);
        if (debug.currentline > 0) {
            hksi_lua_pushfstring(state, "%s:%d: ", debug.short_src, debug.currentline);
            return;
        }
    }
    hksi_lua_pushlstring(state, "", 0);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int Parser::isFollowBlock() const {
    switch (m_lexer->getCurrentToken().getId()) {
    case TK_ELSE:
    case TK_ELSEIF:
    case TK_END:
    case TK_UNTIL:
    case TK_EOS:
        return 1;
    default:
        return 0;
    }
}

void GarbageCollector::clearTableValue() {
    if (!m_jumpPoint)
        m_safeTableValue.t = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *lua_typename(lua_State *apLua_State, int aiValue) {
    return hksi_lua_typename(apLua_State, aiValue);
}

void hks_setfname(lua_State *apLua_State, const char *apString) {
    hksi_hks_setfname(apLua_State, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::saveValue(const HashTable *table) {
    m_safeValue.v.table = const_cast<HashTable *>(table);
    m_safeValue.t = TTABLE;
}

void CodeGenerator::onLocalFunctionStart() {}

void Parser::enterLevel() {
    if (m_numLevels > 127)
        signalError("chunk has too many syntax levels");
    ++m_numLevels;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace StructUtil {

void throwTypeError(lua_State *state, HksObjectType expected, const StructProto *expectedProto, const HksObject *object, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    HksObjectType actual = objectType(object);
    const StructProto * actualProto = actual == TSTRUCT ? object->v.tstruct->getProto() : 0;
    throwTypeError(state, expected, expectedProto, actual, actualProto, format, arguments);
    va_end(arguments);
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal { namespace hks {

void CodeGenerator::onLocalFunctionName(InternString *name) {
    new (&m_functionNameStack.increment()) NamePart(name, NamePart::NAME);
    createLocalVariable(name, 0, TIFUNCTION, 0);
    new (&getExpStack().increment()) ExpDescription(VLOCAL, static_cast<int>(getTopFun().m_firstFreeReg), TIFUNCTION, 0);
    growStack(1);
    updateBlockVars(1);
    getExpStack().increment();
}

void GarbageCollector::clearValue() {
    m_safeValue.t = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_where(lua_State *apLua_State, int aiValue) {
    hksi_luaL_where(apLua_State, aiValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::pushGreyStack(const HksObject *object) {
    if (m_greyStack.m_numEntries == m_greyStack.m_numAllocated) {
        unsigned __int64 newSize = 32;
        if (m_greyStack.m_numAllocated)
            newSize = m_greyStack.m_numAllocated * 2;
        HksObject * oldStorage = m_greyStack.m_storage;
        while ((m_greyStack.m_storage = static_cast<HksObject *>(m_memory->allocateNoHeader(newSize * sizeof(HksObject), Alloc_GC_GreyStack))) == 0)
            OutOfMemoryError(m_mainState, newSize * sizeof(HksObject));
        if (oldStorage) {
            memcpy(m_greyStack.m_storage, oldStorage, m_greyStack.m_numEntries * sizeof(HksObject));
            freeMemoryNoHeader(m_mainState, oldStorage, m_greyStack.m_numAllocated * sizeof(HksObject), Alloc_GC_GreyStack);
        }
        m_greyStack.m_numAllocated = newSize;
    }
    m_greyStack.m_storage[m_greyStack.m_numEntries] = *object;
    ++m_greyStack.m_numEntries;
}

void Parser::leaveLevel() {
    --m_numLevels;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_hks_traceback(lua_State *state, lua_State *traced, int level, int maxLevel) {
    lua_Debug record;
    int status = hksi_lua_status(traced);
    if (level < 0 || (status != LUA_YIELD && status != 0 && status != LUA_ERRRUN)) {
        hksi_lua_pushlstring(state, "stack traceback:\n", 17);
        return;
    }
    int top = hksi_lua_gettop(state);
    hksi_lua_checkstack(state, 4);
    hksi_lua_pushlstring(state, "stack traceback:", 16);
    for (; level < maxLevel; ++level) {
        if (!hksi_lua_getstack(traced, level, &record))
            break;
        if (!hksi_lua_getinfo(traced, "nSl", &record))
            break;
        hksi_lua_pushfstring(state, "\n\t%s:", record.short_src);
        if (record.currentline > 0)
            hksi_lua_pushfstring(state, "%d:", record.currentline);
        if (record.name && *record.name) {
            hksi_lua_pushfstring(state, " in function '%s'", record.name);
        } else {
            switch (*record.what) {
            case 'C':
            case 't':
                hksi_lua_pushlstring(state, " ?", 2);
                break;
            case 'm':
                hksi_lua_pushlstring(state, " in main chunk", 14);
                break;
            default:
                hksi_lua_pushfstring(state, " in function <%s:%d>", record.short_src, record.linedefined);
                break;
            }
        }
        hksi_lua_concat(state, hksi_lua_gettop(state) - top);
    }
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onLocalFunctionEnd() {
    ExpDescription & body = getExpStack().pop();
    storeVariable(getExpStack().getTop(), body);
    const int pc = getTopFun().m_instructions.getSize();
    getTopFun().m_localVarsDebugInfo[getTopFun().m_localVars[getTopFun().m_numActiveLocals - 1]].start_pc = pc;
    getExpStack().decrement();
}

HashTable::Node * HashTable::findKeyIntegerPosition(const int key) const {
    const Node * node = &m_hashPart[HASH_INTEGER(m_mask, key)];
    do {
        if (node->getKeyType() == TNUMBER && node->getKeyNumber() == static_cast<float>(key))
            return const_cast<Node *>(node);
        node = getNextNodeInChain(node);
    } while (node);
    return 0;
}

void CodeGenerator::onFunctionStart() {
    getExpStack().increment();
}

void CodeGenerator::onFunctionNameParsed() {
    getExpStack().increment();
}

void CodeGenerator::onFunctionEnd(const unsigned int line) {
    ExpDescription & body = getExpStack().pop();
    storeVariable(getExpStack().getTop(), body);
    setLastInstructionLine(line);
    getExpStack().decrement();
}

HashTable::Node * HashTable::findKeyStringPosition(InternString * const key) const {
    if (getHashSize() != 0) {
        const Node * node = &m_hashPart[STRING_HASH(m_mask, key)];
        do {
            if (string_equal(node->m_key, MakeString(key)))
                return const_cast<Node *>(node);
            node = getNextNodeInChain(node);
        } while (node);
    }
    return 0;
}

void CodeGenerator::onFunctionFirstName(InternString *name) {
    new (&m_functionNameStack.increment()) NamePart(name, NamePart::NAME);
    resolveVariable(name, getTopExp());
}

void GarbageCollector::pushTableRehashStack(HashTable *table) {
    if (m_remarkStack.m_numEntries == m_remarkStack.m_numAllocated) {
        unsigned __int64 newSize = 8;
        if (m_remarkStack.m_numAllocated)
            newSize = m_remarkStack.m_numAllocated * 2;
        HashTable ** oldStorage = m_remarkStack.m_storage;
        while ((m_remarkStack.m_storage = static_cast<HashTable **>(m_memory->allocateNoHeader(newSize * sizeof(HashTable *), Alloc_GC_GreyStack_RemarkStack))) == 0)
            OutOfMemoryError(m_mainState, newSize * sizeof(HashTable *));
        if (oldStorage) {
            memcpy(m_remarkStack.m_storage, oldStorage, m_remarkStack.m_numEntries * sizeof(HashTable *));
            freeMemoryNoHeader(m_mainState, oldStorage, m_remarkStack.m_numAllocated * sizeof(HashTable *), Alloc_GC_GreyStack_RemarkStack);
        }
        m_remarkStack.m_numAllocated = newSize;
    }
    m_remarkStack.m_storage[m_remarkStack.m_numEntries] = table;
    ++m_remarkStack.m_numEntries;
}

void CodeGenerator::onFunctionNameField(InternString *name) {
    new (&m_functionNameStack.increment()) NamePart(name, NamePart::FIELD);
    generateField(name, getTopExp());
}

void CodeGenerator::onFunctionNeedsSelf(InternString *name) {
    new (&m_functionNameStack.increment()) NamePart(name, NamePart::SELF);
    generateField(name, getTopExp());
}

void CodeGenerator::onRepeatStart() {
    new (&getTopFun().m_loopStack.increment()) LoopState(LoopState::REPEAT);
    LoopState & loop = getTopFun().m_loopStack.getTop();
    loop.m_repeatdata.m_repeatInitLabel = emitCurrentLabel();
    enterBlock(1);
    enterBlock(0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_traceback(lua_State *apLua_State, lua_State *apLua_State2, int aiValue, int aiValue2) {
    hksi_hks_traceback(apLua_State, apLua_State2, aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onRepeatBodyStart() {}

void CodeGenerator::onRepeatBodyEnd() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char * luaL_findtable(lua_State *state, int index, const char *name, int sizeHint) {
    hksi_lua_pushvalue(state, index);
    const char * end;
    do {
        end = strchr(name, '.');
        if (!end)
            end = name + strlen(name);
        hksi_lua_pushlstring(state, name, end - name);
        hksi_lua_rawget(state, -2);
        if (hksi_lua_isnil(state, -1)) {
            hksi_lua_pop(state, 1);
            lua_createtable(state, 0, *end == '.' ? 1 : sizeHint);
            hksi_lua_pushlstring(state, name, end - name);
            hksi_lua_pushvalue(state, -2);
            hksi_lua_settable(state, -4);
        } else if (!hksi_lua_istable(state, -1)) {
            hksi_lua_pop(state, 2);
            return name;
        }
        hksi_lua_remove(state, -2);
        name = end + 1;
    } while (*end == '.');
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onRepeatConditionalStart() {}

void CodeGenerator::onRepeatConditionalEnd() {}

static int remarkStackCompare(const void *a, const void *b) { return *static_cast<const int *>(a) - *static_cast<const int *>(b); }

// When a closure has caught a local of the body, the way out has to close the upvalues, too.
void CodeGenerator::onRepeatEnd() {
    if (!getTopBlock().m_hasUpvals) {
        leaveBlock();
        LoopState & loop = getTopFun().m_loopStack.getTop();
        patchJumpList(getTopFun().m_loopStack.getTop().m_conditionalFalseJump, loop.m_repeatdata.m_repeatInitLabel);
    } else {
        onBreak();
        patchJumpsToHere(getTopFun().m_loopStack.getTop().m_conditionalFalseJump);
        leaveBlock();
        LoopState & loop = getTopFun().m_loopStack.getTop();
        patchJumpList(appendCodeJump(), loop.m_repeatdata.m_repeatInitLabel);
    }
    leaveBlock();
    getTopFun().m_loopStack.decrement();
}

void GarbageCollector::markGreyStack(unsigned __int64 depth) {
    if (m_greyStack.m_storage) {
        HksObject * entry = m_greyStack.m_storage + m_greyStack.m_numEntries - 1;
        while (entry >= m_greyStack.m_storage) {
            HksObject object = *entry--;
            static_cast<ChunkHeader *>(object.v.ptr)->setWhite();
            --m_greyStack.m_numEntries;
            markTObject(&object, 0, depth - 1);
        }
    }

    // A table that was resized more than once is there more than once.
    if (m_remarkStack.m_storage && m_remarkStack.m_numAllocated > 0) {
        qsort(m_remarkStack.m_storage, m_remarkStack.m_numEntries, sizeof(HashTable *), remarkStackCompare);
        HashTable ** entry = m_remarkStack.m_storage + m_remarkStack.m_numEntries - 1;
        while (entry >= m_remarkStack.m_storage) {
            HashTable * table = *entry;
            do {
                --m_remarkStack.m_numEntries;
                --entry;
            } while (entry >= m_remarkStack.m_storage && *entry == table);
            table->setWhite();
            markTable_extend(table, 0, depth - 1);
        }
    }
}

void HashTable::growArray(lua_State *state, const unsigned int size) {
    unsigned int oldSize = m_arraySize;
    HksObject * oldArray = m_arrayPart;
    m_arrayPart = static_cast<HksObject *>(getMemoryNoHeader(state, size * sizeof(HksObject), Alloc_Table_Array));
    m_arraySize = size;
    memset(m_arrayPart, 0, size * sizeof(HksObject));
    memcpy(m_arrayPart, oldArray, oldSize * sizeof(HksObject));
    if (oldSize)
        freeMemoryNoHeader(state, oldArray, oldSize * sizeof(HksObject), Alloc_Table_Array);
}

void CodeGenerator::onForStart() {
    enterBlock(1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_hksL_loadstring(lua_State *state, const HksCompilerSettings &settings, const char *string) { return hksi_hksL_loadbuffer(state, settings, string, strlen(string), string); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForEnd() {
    leaveBlock();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksL_loadstring(lua_State *apLua_State, const HksCompilerSettings &arHksCompilerSettings, const char *apString) {
    return hksi_hksL_loadstring(apLua_State, arHksCompilerSettings, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForListStart() {
    LoopState * loop = new (&getTopFun().m_loopStack.increment()) LoopState(LoopState::FOR);
    loop->m_fordata.m_firstRegister = getTopFun().m_firstFreeReg;
    loop->m_fordata.m_isNumeric = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_luaL_loadstring(lua_State *apLua_State, const char *apString) {
    return hksi_hksL_loadstring(apLua_State, apLua_State->m_global->m_compilerSettings, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForListIteratorsStart() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    loop.m_fordata.m_numVars = 0;
    createLocalVariable("(for generator)", loop.m_fordata.m_numVars++, TNONE, 0);
    createLocalVariable("(for state)", loop.m_fordata.m_numVars++, TNONE, 0);
    createLocalVariable("(for control)", loop.m_fordata.m_numVars++, TNONE, 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void lua_concat(lua_State *apLua_State, int aiValue) {
    hksi_lua_concat(apLua_State, aiValue);
}

int luaL_loadstring(lua_State *apLua_State, const char *apString) {
    return hksi_luaL_loadstring(apLua_State, apString);
}

void hksi_lua_createtable(lua_State *state, int numArray, int numHash) {
    HksObject object;
    object.v.table = HashTable::Create(state, numArray, numHash);
    object.t = TTABLE;
    S_API_STACK_PUSH(state, object);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForListIterator(InternString *name) { createLocalVariable(name, getTopFun().m_loopStack.getTop().m_fordata.m_numVars++, TNONE, 0); }

void GarbageCollector::cleanWeakTables() {
    HksObject key;
    HksObject nilValue = NilValue;
    for (int i = 0; i < m_weakStack.m_numEntries; ++i) {
        WeakStack_Entry & entry = m_weakStack.m_storage[i];
        HashTable * table = entry.m_table;
        int weakness = entry.m_weakness;
        HksObject value;
        key = NilValue;
        value = table->getNext(&key);
        while (RegType(value) != TNIL) {
            if (isWeakType(objectType(&key)) && (weakness & 2) && static_cast<GenericChunkHeader *>(key.v.ptr)->isWhite()) {
                table->tableInsert(m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }
            if (isWeakType(RegType(value)) && (weakness & 1) && static_cast<GenericChunkHeader *>(value.v.ptr)->isWhite()) {
                table->tableInsert(m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }
            value = table->getNext(&key);
        }
        m_stepsLeft -= m_costs.m_traverseWeakTable;
    }
    m_weakStack.m_numEntries = 0;
}

void CodeGenerator::onForListIteratorsEnd() {}

void CodeGenerator::onForListIterSourceStart() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    loop.m_fordata.m_firstLine = m_stateInterface->getCurrentLine();
    getExpStack().increment();
    new (&getTopFun().m_expListStack.increment()) FunctionGenerationState::ExpListEntry(m_state);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void lua_createtable(lua_State *apLua_State, int aiValue, int aiValue2) {
    hksi_lua_createtable(apLua_State, aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForListIterSourceEnd(const unsigned int numExpressions) {
    fixExpressionForAssignment(3, numExpressions);
    checkStackGrownBy(3);
    getTopFun().m_loopStack.getTop().m_fordata.m_numVars -= 3;
    getExpStack().decrement();
    getTopFun().m_expListStack.destructDecrement();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_lua_error(lua_State *apLua_State) {
    return hksi_hks_error(apLua_State, LUA_ERRRUN);
}

int lua_error(lua_State *apLua_State) {
    return hksi_lua_error(apLua_State);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForListEnd() {
    getTopFun().m_loopStack.decrement();
}

void CodeGenerator::onForNumericStart(const unsigned int line) {
    LoopState * loop = new (&getTopFun().m_loopStack.increment()) LoopState(LoopState::FOR);
    loop->m_fordata.m_firstRegister = getTopFun().m_firstFreeReg;
    loop->m_fordata.m_firstLine = line;
    loop->m_fordata.m_isNumeric = 1;
    createLocalVariable("(for index)", 0, TNUMBER, 0);
    createLocalVariable("(for limit)", 1, TNUMBER, 0);
    createLocalVariable("(for step)", 2, TNUMBER, 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_hks_error(lua_State *state, HksError error) {
    CallSite * callSite = state->m_callsites;
    state->m_global->m_collector.clearTableValue();
    state->m_error = HKS_THROWING_ERROR;
    if (callSite)
        longjmp(callSite->m_jumpBuffer, error);
    if (state->m_global->m_panicFunction)
        state->m_global->m_panicFunction(state);
    return hksDefaultPanic(state);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForNumericIterator(InternString *apInternString) {
    createLocalVariable(apInternString, 3, TNONE, 0);
}

void CodeGenerator::onForNumericInitValueStart() {}

int GarbageCollector::markMethod(Method *method) {
    method->setBlack();
    int count = 1;
    unsigned int i;
    if (method->m_debug) {
        if (method->m_debug->source) {
            markInternString(method->m_debug->source);
            ++count;
        }
        if (method->m_debug->name) {
            markInternString(method->m_debug->name);
            ++count;
        }
        for (i = 0; i < method->m_debug->localInfo.size; ++i)
            markInternString(method->m_debug->localInfo.data[i].name);
        count += method->m_debug->localInfo.size;
        for (i = 0; i < method->m_debug->upvalInfo.size; ++i)
            markInternString(method->m_debug->upvalInfo.data[i]);
        count += method->m_debug->upvalInfo.size;
    }
    for (i = 0; i < method->constants.size; ++i) {
        const HksObject * constant = &method->constants.data[i];
        if (objectType(constant) == TSTRING) {
            markInternString(constant->v.str);
            ++count;
        }
    }
    for (i = 0; i < method->children.size; ++i)
        count += markMethod(method->children.data[i]);
    return count;
}

void CodeGenerator::onForNumericInitValueEnd() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

// Makes a table with the slots of the structure on the top of the stack.
void hksL_totable(lua_State *state) {
    hksi_lua_checkstack(state, 5);
    luaL_checktype(state, -1, LUA_TSTRUCT);
    int source = hksi_lua_gettop(state);
    const StructInst * instance = state->m_apistack.top[-1].v.tstruct;
    int arraySize = 0;
    int hashSize = static_cast<int>(instance->getProto()->getSlotsSize());
    if (instance->getMetatable())
        --hashSize;
    const HashTable * table = instance->getBackTable();
    if (table) {
        hashSize += (table->getHashSize() >> 1) - 1;
        arraySize = table->getArraySize();
    }
    lua_createtable(state, arraySize, hashSize);
    int destination = hksi_lua_gettop(state);
    hksi_lua_pushnil(state);
    while (hksi_lua_next(state, source)) {
        hksi_lua_pushvalue(state, -2);
        hksi_lua_pushvalue(state, -2);
        hksi_lua_rawset(state, destination);
        hksi_lua_pop(state, 1);
    }
    if (hksi_lua_getmetatable(state, source))
        hksi_lua_setmetatable(state, destination);
    hksi_lua_remove(state, source);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForNumericLimitValueStart() {}

void CodeGenerator::onForNumericLimitValueEnd() {}

void CodeGenerator::onForNumericStepValueStart() {}

void CodeGenerator::onForNumericStepValueEnd() { getTopFun().m_loopStack.getTop().m_fordata.m_numVars = 1; }

void CodeGenerator::onForNumericDefaultStep() {
    const unsigned int step = resolveConstant(1.0f);
    appendCodeABx(HKS_OPCODE_LOADK, getTopFun().m_firstFreeReg, step);
    growStack(1);
    getTopFun().m_loopStack.getTop().m_fordata.m_numVars = 1;
}

void CodeGenerator::onForNumericEnd() {
    getTopFun().m_loopStack.decrement();
}

void CodeGenerator::onForBody() {
    updateBlockVars(3);
}

void CodeGenerator::onForBodyStart() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    if (loop.m_fordata.m_isNumeric)
        loop.m_fordata.m_prepInstructionPC = appendCodeAsBx(HKS_OPCODE_FORPREP, loop.m_fordata.m_firstRegister, -1);
    else
        loop.m_fordata.m_prepInstructionPC = appendCodeJump();
    enterBlock(0);
    updateBlockVars(loop.m_fordata.m_numVars);
    growStack(loop.m_fordata.m_numVars);
    HksDynamicVector<FunctionGenerationState::TypeInfo, 16, 2> & typing = getTopFun().m_localVarsTyping;
    unsigned int variable = getTopFun().m_numActiveLocals - 1;
    for (unsigned __int64 i = 0; i < loop.m_fordata.m_numVars; ++i) {
        emitTypeCheck(typing[variable], variable);
        --variable;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_error(lua_State *apLua_State, HksError aeHksError) {
    return hksi_hks_error(apLua_State, aeHksError);
}

lua_Alloc hksi_lua_getallocf(lua_State *state, void ** userData) { return state->m_global->m_memory.getAllocator(userData); }

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::processInternList() {
    lua_State * state = m_mainState;
    StringTable & table = state->m_global->m_stringTable;
    unsigned int size = table.getSize();
    if (size != m_stringTableSize) {
        m_stringTableSize = size;
        m_stringTableIndex = 0;
    }

    unsigned int index = m_stringTableIndex;
    int stepsLeft = m_stepsLeft;
    while (index < size) {
        InternString * string = table.get(index);
        if (!string || string->isStatic()) {
            ++index;
            continue;
        }
        if (!string->isBlack() && !string->isCompilerTemp()) {
            index = table.removeItem(state, index);
            stepsLeft -= m_costs.m_removeString;
        } else {
            string->setWhite();
            ++index;
        }
        stepsLeft -= m_costs.m_traverseString;
        m_stringTableIndex = index;
        checkLocalIncrement(stepsLeft);
    }
    m_stepsLeft = stepsLeft;
    m_stringTableIndex = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_Alloc lua_getallocf(lua_State *state, void ** userData) { return hksi_lua_getallocf(state, userData); }

void hksi_hksL_checkstruct(lua_State *state, int index, const char *name, int id) {
    hksi_luaL_checktype(state, index, LUA_TSTRUCT);
    const StructProto * proto = indexToHksObjectFast(state, index)->v.tstruct->getProto();
    const InternString * actualName;
    if (id != -1) {
        if (proto->getIndex() == id)
            return;
        actualName = proto->getName();
    } else {
        actualName = proto->getName();
        if (strcmp(actualName->getData(), name) == 0)
            return;
    }
    hksi_luaL_argerror(state, index, hksi_lua_pushfstring(state, "instance of '%s' expected, got '%s'", name, actualName->getData()));
}

void * hksi_lua_newuserdata(lua_State *state, unsigned __int64 size) {
    UserData * userData = UserData::Create(state, size);
    S_API_STACK_PUSH(state, MakePointer(userData, TUSERDATA));
    state->m_global->m_collector.writeBarrierNewUserdata(userData);
    return userData->getData();
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForBodyEnd() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    leaveBlock();
    patchJumpsToHere(loop.m_fordata.m_prepInstructionPC);
    unsigned int pc;
    if (loop.m_fordata.m_isNumeric)
        pc = appendCodeAsBx(HKS_OPCODE_FORLOOP, loop.m_fordata.m_firstRegister, -1);
    else
        pc = appendCodeABC(HKS_OPCODE_TFORLOOP, loop.m_fordata.m_firstRegister, 0, loop.m_fordata.m_numVars);
    setLastInstructionLine(loop.m_fordata.m_firstLine);
    if (!loop.m_fordata.m_isNumeric)
        pc = appendCodeJump();
    patchJumpList(pc, loop.m_fordata.m_prepInstructionPC + 1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void *lua_newuserdata(lua_State *apLua_State, unsigned __int64 aiValue) {
    return hksi_lua_newuserdata(apLua_State, aiValue);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onWhileStart() {
    CodeGenerator::LoopState &kIncrement = getTopFun().m_loopStack.increment();
    if (&kIncrement) {
        kIncrement.m_kind = CodeGenerator::LoopState::WHILE;
        kIncrement.m_conditionalFalseJump = -1;
    }
}

void CodeGenerator::onWhileConditionStart() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    loop.m_whiledata.m_whileInitLabel = emitCurrentLabel();
    LoopState & top = getTopFun().m_loopStack.getTop();
    top.m_whiledata.m_firstLine = m_stateInterface->getCurrentLine();
}

void CodeGenerator::onWhileConditionEnd() {
    enterBlock(1);
}

void CodeGenerator::onWhileBodyStart() {}

static void swap_state_contents(lua_State *a, lua_State *b) {
    ktl::hksSwap(a->m_callStack, b->m_callStack);
    ktl::hksSwap(a->m_apistack, b->m_apistack);
    ktl::hksSwap(a->pending, b->pending);
    ktl::hksSwap(a->m_name, b->m_name);
}

void CodeGenerator::onWhileBodyEnd() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    patchJumpList(appendCodeJump(), loop.m_whiledata.m_whileInitLabel);
    setLastInstructionLine(getTopFun().m_loopStack.getTop().m_whiledata.m_firstLine);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksL_checkstruct(lua_State *apLua_State, int aiValue, const char *apString, int aiValue2) {
    hksi_hksL_checkstruct(apLua_State, aiValue, apString, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onWhileEnd() {
    leaveBlock();
    patchJumpsToHere(getTopFun().m_loopStack.getTop().m_conditionalFalseJump);
    getTopFun().m_loopStack.decrement();
}

int GarbageCollector::finalize(lua_State *state, UserData *userData) {
    if (userData->m_meta) {
        HksObject finalizer = HKS_METATABLE_GET(m_mainState, userData->m_meta, M_GC);
        if (RegType(finalizer) != TNIL) {
            HksObject * top = state->m_apistack.top;
            top[0] = finalizer;
            top[1] = MakePointer(userData, TUSERDATA);
            state->m_apistack.top = top + 2;
            hksi_lua_call(state, 1, 0);
            return m_costs.m_finalizeUserdataGcMM;
        }
    }
    return m_costs.m_finalizeUserdataNoMM;
}

void CodeGenerator::onIfStart() {
    new (&getTopFun().m_loopStack.increment()) LoopState(LoopState::IF);
    getTopFun().m_loopStack.getTop().m_ifdata.m_ifEscapeList = -1;
}

void CodeGenerator::onIfBranch() {}

void CodeGenerator::onIfThenStart() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    getTopFun().m_loopStack.getTop().m_ifdata.m_ifFlist = loop.m_conditionalFalseJump;
}

void GarbageCollector::shutdown() {
    m_jumpPoint = reinterpret_cast<jmp_buf *>(-1);
    m_stepsLeft = 1;
    m_target = INT_MIN;
    m_lastBlackUD = static_cast<UserData *>(m_mainState->m_global->m_userDataList.getStartPrev());
    m_activeUD = static_cast<UserData *>(m_mainState->m_global->m_userDataList.getStart());
    finalizeUserdata(m_mainState);
    m_mainState->m_global->m_userDataList.clearList();
    m_finalizerState = 0;
    if (m_greyStack.m_storage)
        freeMemoryNoHeader(m_mainState, m_greyStack.m_storage, m_greyStack.m_numAllocated * sizeof(HksObject), Alloc_GC_GreyStack);
    if (m_remarkStack.m_storage)
        freeMemoryNoHeader(m_mainState, m_remarkStack.m_storage, m_remarkStack.m_numAllocated * sizeof(HashTable *), Alloc_GC_GreyStack_RemarkStack);
    if (m_resumeStack.m_storage)
        freeMemoryNoHeader(m_mainState, m_resumeStack.m_storage, m_resumeStack.m_numAllocated * sizeof(ResumeData_Entry), Alloc_GC_VisitStack);
    if (m_weakStack.m_storage)
        freeMemoryNoHeader(m_mainState, m_weakStack.m_storage, m_weakStack.m_numAllocated * sizeof(WeakStack_Entry), Alloc_GC_WeakStack);
}

void CodeGenerator::onIfThenEnd() {}

void CodeGenerator::onElseifStart() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    concatJumpLists(loop.m_ifdata.m_ifEscapeList, appendCodeJump());
    patchJumpsToHere(getTopFun().m_loopStack.getTop().m_ifdata.m_ifFlist);
}

void CodeGenerator::onElseStart() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    concatJumpLists(loop.m_ifdata.m_ifEscapeList, appendCodeJump());
    patchJumpsToHere(getTopFun().m_loopStack.getTop().m_ifdata.m_ifFlist);
}

void CodeGenerator::onElseEnd() {
    patchJumpsToHere(getTopFun().m_loopStack.getTop().m_ifdata.m_ifEscapeList);
    getTopFun().m_loopStack.decrement();
}

void CodeGenerator::onIfEnd() {
    LoopState & loop = getTopFun().m_loopStack.getTop();
    concatJumpLists(getTopFun().m_loopStack.getTop().m_ifdata.m_ifEscapeList, loop.m_ifdata.m_ifFlist);
    patchJumpsToHere(getTopFun().m_loopStack.getTop().m_ifdata.m_ifEscapeList);
    getTopFun().m_loopStack.decrement();
}

void CodeGenerator::generateField(InternString *name, ExpDescription &object) {
    fixExpressionToAnyRegister(object);
    ExpDescription key;
    initConstantString(key, name);
    indexExpression(object, key);
}

void HashTable::tableInsert(lua_State *state, const HksObject *key, const HksObject *value) {
    if (objectType(key) == TNUMBER) {
        int index;
        if (hks_getIntegerValue(key->v.number, index) && index > 0 && static_cast<unsigned int>(--index) < m_arraySize) {
            m_arrayPart[static_cast<unsigned int>(index)] = *value;
            GC_WRITE_BARRIER(state->m_global->m_collector, this, value);
            return;
        }
    }
    insert(state, key, value);
    GC_WRITE_BARRIER(state->m_global->m_collector, this, value);
}

void GarbageCollector::createFinalizerState() {
    m_finalizerState = hksi_lua_newthread(m_mainState);
    m_finalizerState->m_name = const_cast<InternString *>(&StaticStringCache::s_strings[STATIC_STRING_FINALIZER_STATE]);
    hksi_hks_pushnamedcclosure(m_finalizerState, &GarbageCollector::luaWrapper_finalizeUserdata, 0, "&GarbageCollector::luaWrapper_finalizeUserdata", 0);
    hksi_lua_pop(m_mainState, 1);
}

void CodeGenerator::storeVariable(ExpDescription &variable, ExpDescription &value) {
    switch (variable.m_kind) {
    case VINDEXED:
        {
            const unsigned int source = transformExpressionToRK(value);
            appendCodeABC(HKS_OPCODE_SETTABLE, variable.getInfo(), variable.getAux(), source);
        }
        break;
    case VSLOT: {
        const unsigned int source = transformExpressionToRK(value);
        HksObject key = variable.getStructIndex();
        if (objectType(&key) == TSTRING) {
            StructResolutionChain chain;
            const StructChainResult result = resolveStructWrite(variable.getProto(), key.v.str, chain);
            if (result == SLOT_FOUND) {
                const StructAssignmentType type = checkSlotAssign(key.v.str, value, chain);
                if (type == STRUCT_ASSIGN_NIL && chain.m_chain.getSize() == 1) {
                    appendCodeABC(HKS_OPCODE_SETSLOTN, variable.getInfo(), 0, chain.m_chain[0].m_slot->getSlotPosIndex());
                } else if (type == STRUCT_ASSIGN_NOTP && chain.m_chain.getSize() == 1) {
                    appendCodeABC(HKS_OPCODE_SETSLOTI, variable.getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex(), source);
                } else if (type == STRUCT_ASSIGN_GEN && chain.m_chain.getSize() == 1) {
                    if (chain.m_resultType == TSTRUCT) {
                        appendCodeABC(HKS_OPCODE_SETSLOTS, variable.getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex(), source);
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultProto->getIndex());
                    } else {
                        appendCodeABC(HKS_OPCODE_SETSLOT, variable.getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex(), source);
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultType);
                    }
                } else if (type == STRUCT_ASSIGN_RUNTIME) {
                    appendCodeABC(HKS_OPCODE_SETTABLE, variable.getInfo(), variable.getAux(), source);
                } else {
                    appendCodeABC(HKS_OPCODE_SETSLOTMT, variable.getInfo(), (chain.m_chain.getSize() / 3) | ((chain.m_resultType == TNONE ? 0 : chain.m_resultType) << 4), source);
                    if (chain.m_resultType == TSTRUCT)
                        appendCodeABx(HKS_OPCODE_DATA, 0, chain.m_resultProto->getIndex());
                    for (unsigned int i = 0; i / 3 < chain.m_chain.getSize() / 3; i += 3) {
                        const unsigned int metaSlot = chain.m_chain[i + 2].m_slot->getSlotPosIndex();
                        int slot = 0;
                        if (chain.m_chain[i].m_slot)
                            slot = chain.m_chain[i].m_slot->getSlotPosIndex();
                        appendCodeABx(HKS_OPCODE_DATA, slot, metaSlot);
                    }
                    appendCodeABx(HKS_OPCODE_DATA, chain.m_chain[chain.m_chain.getSize() - 1].m_slot->getSlotPosIndex(), 0);
                }
            } else if (result == SLOT_RUNTIME) {
                appendCodeABC(HKS_OPCODE_SETTABLE, variable.getInfo(), variable.getAux(), source);
            } else {
                signalError("Cannot resolve slot '%s' in instance of '%s' for assignment.", key.v.str, variable.getProto()->getName());
            }
        } else {
            appendCodeABC(HKS_OPCODE_SETTABLE, variable.getInfo(), variable.getAux(), source);
        }
        break;
    }
    case VGLOBAL:
        {
            const unsigned int source = fixExpressionToAnyRegister(value);
            appendCodeABx(HKS_OPCODE_SETGLOBAL, source, variable.getInfo());
        }
        break;
    case VUPVAL: {
        const unsigned int source = fixExpressionToAnyRegister(value);
        if (variable.m_inferredType != TNONE && checkTypedAssign(variable.m_inferredType, variable.m_inferredProto, value)) {
            FunctionGenerationState::TypeInfo type;
            type.m_type = variable.m_inferredType;
            type.m_proto = variable.m_inferredProto;
            type.m_isStaticType = 1;
            emitTypeCheck(type, source);
        }
        appendCodeABC(HKS_OPCODE_SETUPVAL, source, variable.getInfo(), 0);
        break;
    }
    case VLOCAL: {
        freeExpressionTemporary(value);
        transformJumpyToRegister(value, variable.getInfo());
        const FunctionGenerationState::TypeInfo type = getTopFun().m_localVarsTyping[variable.getInfo()];
        if (type.m_isStaticType && checkTypedAssign(type.m_type, type.m_proto, value))
            emitTypeCheck(type, variable.getInfo());
        return;
    }
    default:
        break;
    }
    freeExpressionTemporary(value);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

// The mspaces of Doug Lea's malloc 2.8.4 (public domain). The pages come from the allocator that the space was made with.
static malloc_params mparams;

static msegmentptr segment_holding(mstate m, char *addr) {
    msegmentptr sp = &m->seg;
    for (;;) {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

int GarbageCollector::luaWrapper_finalizeUserdata(lua_State *state) {
    if (state->m_global->m_collector.m_jumpPoint != reinterpret_cast<jmp_buf *>(-1))
        state->m_global->m_collector.finalizeUserdataWorker(state);
    else
        state->m_global->m_collector.finalizeALLUserdataWorker(state);
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_lua_resume(lua_State *state, int numArgs) {
    if (stateIsMain(state))
        return hksi_luaL_error(state, "You cannot resume the main state");
    if (state->m_status != lua_State::NEW && state->m_status != lua_State::YIELDED) {
        hksi_lua_pushstring(state, "cannot resume non-suspended coroutine");
        return LUA_ERRRUN;
    }
    if (runProtected(state, vm_resume, reinterpret_cast<void *>(static_cast<__int64>(numArgs)), 0)) {
        state->m_status = lua_State::DEAD_ERROR;
        state->m_error = LUA_ERRRUN;
    }
    return hksi_lua_status(state);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// The finalizers run on the stacks of a state of their own, under the calling state's name.
void GarbageCollector::finalizeUserdata(lua_State *state) {
    m_finalizing = 1;
    if (!m_finalizerState)
        createFinalizerState();
    swap_state_contents(state, m_finalizerState);

    hksi_lua_pushvalue(state, -1);
    while (hksi_lua_pcall(state, 0, 1, 0)) {
        // The finalizer failed: the object goes, and the worker continues with the next one.
        UserData * next = static_cast<UserData *>(m_activeUD->getNext());
        hksi_lua_settop(state, 1);
        freeMemoryNoHeader(m_mainState, m_activeUD, m_activeUD->getAllocatedSize(), Alloc_UserData);
        m_activeUD = next;
        hksi_lua_pushvalue(state, -1);
    }
    int finished = hksi_lua_tointeger(state, 2);
    hksi_lua_settop(state, 1);

    swap_state_contents(state, m_finalizerState);
    m_finalizing = 0;
    if (!finished)
        yield(0);
}

void HashTable::insertValueIntoArrayPart(lua_State *state, int key, const HksObject *value) {
    unsigned int size = key;
    setArraySize(state, size);
    m_arrayPart[size - 1] = *value;
    GC_WRITE_BARRIER(state->m_global->m_collector, this, value);
}

HksObject HashTable::getValueFromArrayPart(int key) {
    unsigned int index = --key;
    if (index < m_arraySize)
        return m_arrayPart[index];
    HksObject none;
    none.t = TNIL;
    return none;
}

// The first element of a table that is used for luaL_ref is a string that tells so, the second the first free reference.
bool HashTable::isUsedForReffing(lua_State *) const {
    if (m_arraySize == 0)
        return false;
    const HksObject marker = m_arrayPart[0];
    return marker.v.str == &StaticStringCache::s_strings[STATIC_STRING_IS_USED_FOR_REFFING] && (marker.t & 0xf) == TSTRING;
}

void HashTable::assertCanUseForReffing(lua_State *apLua_State) const {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_resume(lua_State *apLua_State, int aiValue) {
    return hksi_lua_resume(apLua_State, aiValue);
}

int hksi_lua_yield(lua_State *state, int numResults) {
    if (state->m_status != lua_State::RUNNING) {
        if (state->m_status == lua_State::YIELDED)
            return hksi_luaL_error(state, "attempt to yield a yielded coroutine");
        return hksi_luaL_error(state, "attempt to yield a paused coroutine");
    }
    if (state->m_numberOfCCalls > 1)
        return hksi_luaL_error(state, "attempt to yield across metamethod/C-call boundary");
    if (stateIsMain(state))
        return hksi_luaL_error(state, "You cannot yield the main state");

    for (int i = 0; i < numResults; ++i)
        state->m_apistack.base[i] = state->m_apistack.top[i - numResults];
    state->m_apistack.top = state->m_apistack.base + numResults;
    state->m_status = lua_State::YIELDED;
    return HKS_YIELD;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int HashTable::prepareForReffing(lua_State *state) {
    const int FIRST_REFERENCE = 2;
    setArraySize(state, 4);
    if (RegString(m_arrayPart[0]) == &StaticStringCache::s_strings[STATIC_STRING_IS_USED_FOR_REFFING] || RegType(m_arrayPart[0]) == TSTRING)
        return static_cast<int>(reinterpret_cast<__int64>(RegPointer(m_arrayPart[1])));

    // The free elements are a list: each has the index of the next.
    m_arrayPart[0] = MakePointer(&StaticStringCache::s_strings[STATIC_STRING_IS_USED_FOR_REFFING], TSTRING);
    m_arrayPart[1] = MakePointer(reinterpret_cast<void *>(FIRST_REFERENCE), TLIGHTUSERDATA);
    for (unsigned int i = FIRST_REFERENCE; i < m_arraySize - 1; ++i)
        m_arrayPart[i] = MakePointer(reinterpret_cast<void *>(static_cast<unsigned __int64>(i + 1)), TLIGHTUSERDATA);
    m_arrayPart[m_arraySize - 1] = MakePointer(0, TLIGHTUSERDATA);
    return FIRST_REFERENCE;
}

void GarbageCollector::finalizeALLUserdataWorker(lua_State *state) {
    UserData * userData = m_activeUD;
    m_finalizing = 1;
    while (userData) {
        UserData * next = static_cast<UserData *>(userData->getNext());
        m_activeUD = userData;
        finalize(state, userData);
        freeMemoryNoHeader(m_mainState, userData, userData->getAllocatedSize(), Alloc_UserData);
        userData = next;
    }
    m_finalizing = 0;
    hksi_lua_pushinteger(state, 1);
}

void GarbageCollector::finalizeUserdataWorker(lua_State *state) {
    UserData * userData = m_activeUD;
    while (userData) {
        UserData * next = static_cast<UserData *>(userData->getNext());
        int stepsLeft;
        if (!userData->isBlack()) {
            m_lastBlackUD->setNext(next);
            m_activeUD = userData;
            int steps = finalize(state, userData);
            next = static_cast<UserData *>(userData->getNext());
            freeMemoryNoHeader(m_mainState, userData, userData->getAllocatedSize(), Alloc_UserData);
            stepsLeft = m_stepsLeft - steps;
        } else {
            m_lastBlackUD = userData;
            userData->setWhite();
            stepsLeft = m_stepsLeft - m_costs.m_traverseUserdata;
        }
        m_activeUD = next;
        if (stepsLeft < m_target) {
            hksi_lua_pushinteger(state, 0);
            return;
        }
        m_stepsLeft = stepsLeft;
        userData = next;
    }
    m_lastBlackUD = static_cast<UserData *>(state->m_global->m_userDataList.getStartPrev());
    hksi_lua_pushinteger(state, 1);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_yield(lua_State *apLua_State, int aiValue) {
    return hksi_lua_yield(apLua_State, aiValue);
}

void hksi_lua_setallocf(lua_State *state, lua_Alloc allocator, void *userData) { state->m_global->m_memory.setAllocator(allocator, userData); }

void lua_setallocf(lua_State *apLua_State, void *(*apValue)(void *, void *, unsigned __int64, unsigned __int64), void *apBuffer) {
    hksi_lua_setallocf(apLua_State, apValue, apBuffer);
}

void hksi_hks_graphheap(lua_State *apLua_State, const char *apString) {
    hks::HeapVisualizer kHeapVisualizer(apLua_State, apString);
}

void hks_graphheap(lua_State *apLua_State, const char *apString) {
    hksi_hks_graphheap(apLua_State, apString);
}

void hksi_hks_memorystats(lua_State *state, const char *fileName) { MemoryAllocationsByType statistics(state, fileName); }

void hks_memorystats(lua_State *apLua_State, const char *apString) {
    hksi_hks_memorystats(apLua_State, apString);
}

int hksi_hks_debugbreakpoint(lua_State *apLua_State, const char *apString) {
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static void RemoveLuaPlusReferencesToCoroutine(lua_State *state) {
    lua_State * root = state->m_global->m_root;
    for (LuaPlus::LuaObject * object = state->m_global->m_luaplusObjectList; object; object = object->m_next) {
        if (object->GetCState() == state)
            object->m_state = LuaPlus::LuaState::CastState(root);
    }
}

void GarbageCollector::processAllCoroutines() {
    lua_State ** link = &m_mainState->m_next;
    for (lua_State * state = *link; state; state = state->m_next) {
        if (!state->isBlack()) {
            closePendingUpvalues(state, state->m_apistack.bottom);
            RemoveLuaPlusReferencesToCoroutine(state);
            *link = state->m_next;
            m_stepsLeft -= m_costs.m_cleanCoroutine;
        } else {
            link = &state->m_next;
            m_stepsLeft -= m_costs.m_traverseCoroutine;
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_debugbreakpoint(lua_State *apLua_State, const char *apString) {
    return hksi_hks_debugbreakpoint(apLua_State, apString);
}

void hksi_hks_setgcweights(lua_State *apLua_State, const hks::HksGcWeights &arHksGcWeights) {
    apLua_State->m_global->m_collector.setWeights(arHksGcWeights);
}

void hks_setgcweights(lua_State *apLua_State, const hks::HksGcWeights &arHksGcWeights) {
    hksi_hks_setgcweights(apLua_State, arHksGcWeights);
}

const hks::HksGcWeights &hksi_hks_getgcweights(lua_State *apLua_State) {
    return apLua_State->m_global->m_collector.getWeights();
}

const hks::HksGcWeights &hks_getgcweights(lua_State *apLua_State) {
    return hksi_hks_getgcweights(apLua_State);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void GarbageCollector::markStateStacks(unsigned __int64 depth) {
    lua_State * state = m_startOfStateStackList;
    while (state) {
        m_currentState = state;
        if (state->isBlack()) {
            ApiStack & stack = state->m_apistack;
            if (stack.top)
                memset(stack.top, 0, (stack.alloc_top + 5 - stack.top - 1) * sizeof(HksObject));
            for (HksObject * object = stack.bottom; object < stack.top; ++object)
                markTObject(object, 0, depth - 1);
        }
        state = state->m_nextStateStack;
    }
    m_currentState = 0;
}

int runProtectedAndFixStack(lua_State *state, ProtectedFunction function, void *data, int numResults) {
    int base = static_cast<int>(state->m_apistack.base - state->m_apistack.bottom);
    int top = static_cast<int>(state->m_apistack.top - state->m_apistack.bottom);
    int level = state->m_callStack.getLevel();
    int numberOfCCalls = state->m_numberOfCCalls;
    bool inHook = state->m_debugHook.m_inuse;

    int status = runProtected(state, function, data, numResults);
    if (status == 0) {
        HksObject * destination = state->m_apistack.bottom + top;
        const HksObject * source = state->m_apistack.top - numResults;
        for (int i = 0; i < numResults; ++i)
            destination[i] = source[i];
        state->m_apistack.base = state->m_apistack.bottom + base;
        state->m_apistack.top = state->m_apistack.bottom + top + numResults;
        return 0;
    }

    state->m_numberOfCCalls = numberOfCCalls;
    state->m_callStack.recoverFromError(state, level, state->m_apistack.bottom + top);
    HksObject * error = state->m_apistack.top - 1;
    state->m_apistack.top = state->m_apistack.bottom + top;
    state->m_apistack.base = state->m_apistack.bottom + base;
    S_API_STACK_PUSH(state, *error);
    if (state->m_debugHook.m_inuse && !inHook) {
        state->m_callStack.endCHook();
        state->m_debugHook.m_inuse = inHook;
    }
    return status;
}

void CodeGenerator::fixReturnCount(ExpDescription &expression, unsigned int count) {
    if (expression.m_kind == VCALL) {
        unsigned int & instruction = getTopFunInst(expression.getInfo());
        getTopFunInst(expression.getInfo()) = SET_INSN_ARGC(instruction, count + 1);
    } else if (expression.m_kind == VVARARG) {
        unsigned int & instruction = getTopFunInst(expression.getInfo());
        getTopFunInst(expression.getInfo()) = SET_INSN_ARGB(instruction, count + 1);
        unsigned int & changed = getTopFunInst(expression.getInfo());
        getTopFunInst(expression.getInfo()) = SET_INSN_ARGA(changed, getTopFun().m_firstFreeReg);
        growStack(1);
    }
}

static void methodAndChildrenMarker(lua_State *state, Method *method) {
    method->setBlack();
    for (unsigned int i = 0; i < method->children.size; ++i) {
        method->children.data[i]->setBlack();
        methodAndChildrenMarker(state, method->children.data[i]);
    }
}

// In a[i], i = ... the table or the key of a variable on the left is itself a variable that changes: it is saved first.
void CodeGenerator::fixAssignmentConflicts() {
    const unsigned int saved = getTopFun().m_firstFreeReg;
    int isConflict = 0;
    ExpDescription & local = getTopExp();
    for (HksDynamicVector<ExpDescription, 4, 2>::iterator it = getTopFun().m_assignLHS.getEndIterator(); it.getValue(); it.prev()) {
        ExpDescription * variable = it.getValue();
        if (variable->m_kind == VINDEXED) {
            if (variable->getInfo() == local.getInfo()) {
                variable->setInfo(saved);
                isConflict = 1;
            }
            if (variable->getAux() == local.getInfo()) {
                variable->setAux(saved);
                isConflict = 1;
            }
        } else if (variable->m_kind == VSLOT) {
            if (variable->getInfo() == local.getInfo()) {
                variable->setInfo(saved);
                isConflict = 1;
            }
        }
    }
    if (isConflict) {
        appendCodeABC(HKS_OPCODE_MOVE, saved, local.getInfo(), 0);
        growStack(1);
    }
}

// Returns whether a whole cycle has ended. Without step limit the collector goes on until then.
int GarbageCollector::increment(lua_State *state, GC_Call_Type type, int size) {
    if (m_jumpPoint)
        return 0;
    jmp_buf jumpPoint;
    m_jumpPoint = &jumpPoint;
    int finished = 0;
    do {
        if (setjmp(jumpPoint)) {
            m_stepsLeft = m_stepLimit;
        } else {
            switch (m_phase) {
            case GCSTARTING:
                m_resumeStack.m_numEntries = 0;
                m_startOfStateStackList = 0;
                m_endOfStateStackList = 0;
                m_currentState = 0;
                m_phase = GCMARKING;
                markState_extend(m_mainState, 0, 300);
            case GCMARKING:
                while (m_resumeStack.m_numEntries > 0) {
                    ResumeData_Entry * entry = &m_resumeStack.m_storage[--m_resumeStack.m_numEntries];
                    switch (entry->State.h.m_type) {
                    case TTHREAD:
                        markState_resume(entry, 300);
                        break;
                    case TTABLE:
                        markTable_resume(entry, 300);
                        break;
                    case TUSERDATA:
                        markUserdata_resume(entry, 300);
                        break;
                    case TIFUNCTION:
                        markClosure_resume(entry, 300);
                        break;
                    case TCFUNCTION:
                        markCClosure_resume(entry, 300);
                        break;
                    case TSTRUCT:
                        markStruct_resume(entry, 300);
                        break;
                    }
                }
                markGreyStack(300);
                if (objectType(&m_safeTableValue) != TNIL)
                    markTObject(&m_safeTableValue, 0, 300);
                if (objectType(&m_safeValue) != TNIL)
                    markTObject(&m_safeValue, 0, 300);
                for (LuaPlus::LuaObject * object = m_mainState->m_global->m_luaplusObjectList; object; object = object->m_next)
                    markTObject(&object->m_object, 0, 300);
                markStateStacks(300);

                for (CodeGenerator * generator = static_cast<CodeGenerator *>(m_compiler); generator; generator = generator->m_next)
                    generator->markMethods(methodAndChildrenMarker);
                for (BytecodeReader * reader = static_cast<BytecodeReader *>(m_bytecodeReader); reader; reader = reader->m_next) {
                    Method * method = reader->getReadMethod();
                    if (method)
                        methodAndChildrenMarker(0, method);
                }
                for (BytecodeWriter * writer = static_cast<BytecodeWriter *>(m_bytecodeWriter); writer; writer = writer->getGcPrev())
                    markTable_extend(writer->getGcTable(), 0, 300);
                for (unsigned __int64 i = 0; i < m_mainState->m_global->m_protoList.m_protoSize; ++i)
                    markStructProto(m_mainState->m_global->m_protoList.m_protoList[i]);
                m_memory->setNewAllocations(MemoryManager::BLACK);
                m_phase = GCCLEANING;
            case GCCLEANING:
                processAllCoroutines();
                cleanWeakTables();
                m_phase = GCCLEANUSERDATA;
                m_lastBlackUD = static_cast<UserData *>(m_mainState->m_global->m_userDataList.getStartPrev());
                m_activeUD = static_cast<UserData *>(m_mainState->m_global->m_userDataList.getStart());
            case GCCLEANUSERDATA:
                finalizeUserdata(state);
                m_phase = GCCLEANSTRINGTABLE;
            case GCCLEANSTRINGTABLE:
                processInternList();
                m_memory->setNewAllocations(MemoryManager::WHITE);
                m_memory->initializeSweep();
                m_phase = GCSWEEPING;
            case GCSWEEPING:
                m_stepsLeft = m_memory->sweep(m_stepsLeft, m_costs.m_freeChunk, m_costs.m_sweepTraverse, m_target);
                checkIncrement(0);
                m_phase = GCFINISHED;
            case GCFINISHED:
                double pause = m_pauseMultiplier;
                pause *= 0.01;
                m_pauseTriggerMemoryUsage = static_cast<unsigned __int64>(m_memory->getOccupiedMemory() * pause);
                m_phase = GCSTARTING;
            }
            finished = 1;
        }
    } while (!finished && m_target == INT_MIN);
    m_jumpPoint = 0;
    return finished;
}

void CodeGenerator::emitInfixCode(unsigned int auiValue, CodeGenerator::ExpDescription &arExpDescription) {
    if (auiValue > 5) {
        if (auiValue != 6) {
            if (auiValue != 13) {
                if (auiValue == 14) {
                    emitGoIfFalse(arExpDescription);
                } else {
                    transformExpressionToRK(arExpDescription);
                    arExpDescription.m_inferredType = TNONE;
                }
            } else {
                emitGoIfTrue(arExpDescription);
            }
        } else {
            fixExpressionToNextRegister(arExpDescription);
        }
    } else if (isNumeralExpression(arExpDescription) == 0) {
        transformExpressionToRK(arExpDescription);
        if (arExpDescription.m_inferredType != TNUMBER)
            arExpDescription.m_inferredType = TNONE;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_combine(lua_State *apLua_State, int aiValue, const char *apString) {
    hksi_hks_combine(apLua_State, aiValue, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::emitPostfixCode(unsigned int op, ExpDescription &left, ExpDescription &right) {
    HksObjectType type;
    switch (op) {
    case OPR_AND: {
        type = TNONE;
        const StructProto * proto = 0;
        if (left.m_inferredType == right.m_inferredType && (left.m_inferredType != TSTRUCT || left.m_inferredProto == right.m_inferredProto)) {
            type = left.m_inferredType;
            proto = left.m_inferredProto;
        }
        transformToRegister(right);
        concatJumpLists(right.m_falseExitsJumpList, left.m_falseExitsJumpList);
        left = right;
        left.m_inferredType = type;
        left.m_inferredProto = proto;
        break;
    }
    case OPR_OR: {
        type = TNONE;
        const StructProto * proto = 0;
        if (left.m_inferredType == right.m_inferredType && (left.m_inferredType != TSTRUCT || left.m_inferredProto == right.m_inferredProto)) {
            type = left.m_inferredType;
            proto = left.m_inferredProto;
        }
        transformToRegister(right);
        concatJumpLists(right.m_trueExitsJumpList, left.m_trueExitsJumpList);
        left = right;
        left.m_inferredType = type;
        left.m_inferredProto = proto;
        break;
    }
    case OPR_CONCAT:
        // a .. (b .. c) is one instruction for the whole range of registers.
        resolveExpressionToValue(right);
        if (right.m_kind == VRELOCABLE && GET_OPCODE(getTopFun().m_instructions[right.getInfo()].code) == HKS_OPCODE_CONCAT) {
            freeExpressionTemporary(left);
            unsigned int & instruction = getTopFun().m_instructions[right.getInfo()].code;
            getTopFun().m_instructions[right.getInfo()].code = SET_INSN_ARGB(instruction, left.getInfo());
            left.m_kind = VRELOCABLE;
            left.setInfo(right.getInfo());
        } else {
            fixExpressionToNextRegister(right);
            emithArithmethics(HKS_OPCODE_CONCAT, left, right);
        }
        left.m_inferredType = left.m_inferredType == TSTRING && right.m_inferredType == TSTRING ? TSTRING : TNONE;
        break;
    case OPR_ADD:
        emithArithmethics(HKS_OPCODE_ADD, left, right);
        break;
    case OPR_SUB:
        emithArithmethics(HKS_OPCODE_SUB, left, right);
        break;
    case OPR_MUL:
        emithArithmethics(HKS_OPCODE_MUL, left, right);
        break;
    case OPR_DIV:
        emithArithmethics(HKS_OPCODE_DIV, left, right);
        break;
    case OPR_MOD:
        emithArithmethics(HKS_OPCODE_MOD, left, right);
        break;
    case OPR_POW:
        emithArithmethics(HKS_OPCODE_POW, left, right);
        break;
    case OPR_EQ:
        emitBooleanCode(HKS_OPCODE_EQ, 1, left, right);
        break;
    case OPR_NE:
        emitBooleanCode(HKS_OPCODE_EQ, 0, left, right);
        break;
    case OPR_LT:
        emitBooleanCode(HKS_OPCODE_LT, 1, left, right);
        break;
    case OPR_LE:
        emitBooleanCode(HKS_OPCODE_LE, 1, left, right);
        break;
    case OPR_GT:
        emitBooleanCode(HKS_OPCODE_LT, 0, left, right);
        break;
    case OPR_GE:
        emitBooleanCode(HKS_OPCODE_LE, 0, left, right);
        break;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

static int init_mparams() {
    if (mparams.magic == 0) {
        size_t magic;
        size_t psize;
        size_t gsize;
        {
            SYSTEM_INFO system_info;
            GetSystemInfo(&system_info);
            psize = system_info.dwPageSize;
            gsize = system_info.dwAllocationGranularity;
        }
        if ((gsize & (gsize - SIZE_T_ONE)) != 0 || (psize & (psize - SIZE_T_ONE)) != 0)
            __debugbreak();
        mparams.granularity = gsize;
        mparams.page_size = psize;
        mparams.mmap_threshold = DEFAULT_MMAP_THRESHOLD;
        mparams.trim_threshold = DEFAULT_TRIM_THRESHOLD;
        mparams.default_mflags = USE_MMAP_BIT | USE_NONCONTIGUOUS_BIT;
        magic = hks_getCycles() ^ static_cast<size_t>(0x5555555555555555);
        magic |= static_cast<size_t>(8U);
        magic &= ~static_cast<size_t>(7U);
        mparams.magic = magic;
    }
    return 1;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::emitPrefixCode(unsigned int op) {
    ExpDescription zero(0.0f);
    ExpDescription & operand = getTopExp();
    switch (op) {
    case OPR_MINUS:
        if (!isNumeralExpression(operand)) {
            fixExpressionToAnyRegister(operand);
            operand.m_inferredType = TNONE;
        }
        emithArithmethics(HKS_OPCODE_UNM, operand, zero);
        break;
    case OPR_NOT:
        emitLogicalNot(operand);
        break;
    case OPR_LEN:
        fixExpressionToAnyRegister(operand);
        emithArithmethics(HKS_OPCODE_LEN, operand, zero);
        break;
    }
}

int CodeGenerator::isNumeralExpression(const CodeGenerator::ExpDescription &arExpDescription) const {
    if (arExpDescription.m_kind == VKNUM && arExpDescription.m_trueExitsJumpList == -1 && arExpDescription.m_falseExitsJumpList == -1)
        return 1;
    return 0;
}

void CodeGenerator::emitLogicalNot(ExpDescription &expression) {
    transformToRegister(expression);
    switch (expression.m_kind) {
    case VNIL:
    case VFALSE:
        expression.m_kind = VTRUE;
        expression.m_inferredType = TBOOLEAN;
        break;
    case VTRUE:
    case VK:
    case VKNUM:
        expression.m_kind = VFALSE;
        expression.m_inferredType = TBOOLEAN;
        break;
    case VJMP:
        invertJump(expression);
        break;
    case VRELOCABLE:
    case VNONRELOC:
        transformToAnyRegister(expression);
        freeExpressionTemporary(expression);
        expression.setInfo(appendCodeABC(HKS_OPCODE_NOT, 0, expression.getInfo(), 0));
        expression.m_kind = VRELOCABLE;
        expression.m_inferredType = TBOOLEAN;
        break;
    default:
        break;
    }
    const int trueExits = expression.m_trueExitsJumpList;
    expression.m_trueExitsJumpList = expression.m_falseExitsJumpList;
    expression.m_falseExitsJumpList = trueExits;
    removeTestValues(expression.m_falseExitsJumpList);
    removeTestValues(expression.m_trueExitsJumpList);
}

void CodeGenerator::emitBooleanCode(Opcode op, int condition, ExpDescription &left, ExpDescription &right) {
    unsigned int a = transformExpressionToRK(left);
    unsigned int b = transformExpressionToRK(right);
    freeExpressionTemporary(right);
    freeExpressionTemporary(left);
    if (!condition && op != HKS_OPCODE_EQ && op != HKS_OPCODE_EQ_BK) {
        // a > b is b < a
        const unsigned int first = a;
        a = b;
        b = first;
        condition = 1;
    }
    left.setInfo(emitBooleanJmp(op, condition, a, b));
    left.m_kind = VJMP;
    left.m_inferredType = TBOOLEAN;
}

unsigned int CodeGenerator::emitBooleanJmp(Opcode aeOpcode, int aiValue, unsigned int auiValue, int aiValue2) {
    appendCodeABC(aeOpcode, aiValue, auiValue, aiValue2);
    return appendCodeJump();
}

unsigned int CodeGenerator::appendCodeJump() {
    int iListJpc = getTopFun().m_listJpc;
    getTopFun().m_listJpc = -1;
    int iAppendCodeAsBx = appendCodeAsBx(HKS_OPCODE_JMP, 0, -1);
    concatJumpLists(iAppendCodeAsBx, iListJpc);
    return iAppendCodeAsBx;
}

void CodeGenerator::concatJumpLists(int &list, int other) {
    if (other == -1)
        return;
    if (list == -1) {
        list = other;
    } else {
        int last = list;
        int next;
        while ((next = getJumpTarget(last)) != -1)
            last = next;
        setJumpTarget(last, other);
    }
}

void GarbageCollector::writeBarrier(const GenericChunkHeader *owner, const HksObject *object) {
    int type = objectType(object);
    if ((type >= TSTRING && type <= TCFUNCTION) || type == TSTRUCT) {
        if (owner->isBlack()) {
            if (type == TSTRING && object->v.str->isStatic())
                return;
            GenericChunkHeader * chunk = static_cast<GenericChunkHeader *>(object->v.ptr);
            if (!chunk->isBlack()) {
                chunk->setBlack();
                if (type != TSTRING)
                    pushGreyStack(object);
            }
        }
    }
}

void CodeGenerator::setJumpTarget(unsigned int pc, int target) {
    unsigned int & instruction = getTopFunInst(pc);
    const int offset = target - (pc + 1);
    if (fabsf(static_cast<float>(offset)) > 65535.0f)
        signalError("Control structure contains too many instructions.");
    instruction = SET_INSN_ARGsBx(instruction, offset);
}

void CodeGenerator::emithArithmethics(Opcode op, ExpDescription &left, ExpDescription &right) {
    if (constantFold(op, left, right))
        return;
    const unsigned int b = op != HKS_OPCODE_UNM && op != HKS_OPCODE_LEN ? transformExpressionToRK(right) : 0;
    const unsigned int a = transformExpressionToRK(left);
    if (a > b) {
        freeExpressionTemporary(left);
        freeExpressionTemporary(right);
    } else {
        freeExpressionTemporary(right);
        freeExpressionTemporary(left);
    }
    left.setInfo(appendCodeABC(op, 0, a, b));
    left.m_kind = VRELOCABLE;
    switch (op) {
    case HKS_OPCODE_ADD:
    case HKS_OPCODE_SUB:
    case HKS_OPCODE_MUL:
    case HKS_OPCODE_DIV:
    case HKS_OPCODE_MOD:
    case HKS_OPCODE_POW:
    case HKS_OPCODE_UNM:
        if (left.m_inferredType != right.m_inferredType || left.m_inferredType != TNUMBER)
            left.m_inferredType = TNONE;
        break;
    case HKS_OPCODE_CONCAT:
        left.m_inferredType = (left.m_inferredType == TNUMBER || left.m_inferredType == TSTRING) && (right.m_inferredType == TNUMBER || right.m_inferredType == TSTRING) ? TSTRING : TNONE;
        break;
    case HKS_OPCODE_LEN:
        left.m_inferredType = left.m_inferredType == TSTRING || left.m_inferredType == TTABLE || left.m_inferredType == TSTRUCT ? TNUMBER : TNONE;
        break;
    default:
        break;
    }
}

void GarbageCollector::tableRehashBarrier(HashTable *table) {
    if (table->isBlack())
        pushTableRehashStack(table);
}

// Too deep a recursion is broken off and goes on from the resume stack.
void GarbageCollector::checkDepth(unsigned __int64 depth, VisitData_Header *visitData) {
    if (depth > 300)
        yield(visitData);
}

void GarbageCollector::profileDumpAllocations() const {}

unsigned __int64 GarbageCollector::getAllocatedSize() const {
    return m_resumeStack.m_numAllocated * sizeof(ResumeData_Entry) + m_greyStack.m_numAllocated * sizeof(HksObject) + m_remarkStack.m_numAllocated * sizeof(HashTable *) + m_weakStack.m_numAllocated * sizeof(WeakStack_Entry);
}

void GarbageCollector::setWeights(const HksGcWeights &arHksGcWeights) {
    m_costs = arHksGcWeights;
    m_unit = m_costs.calculateScale();
}

int CodeGenerator::constantFold(Opcode op, ExpDescription &left, ExpDescription &right) {
    if (!isNumeralExpression(left) || !isNumeralExpression(right))
        return 0;
    const float a = left.getNumericValue();
    const float b = right.getNumericValue();
    float result = 0.0f;
    switch (op) {
    case HKS_OPCODE_ADD:
        result = a + b;
        break;
    case HKS_OPCODE_SUB:
        result = a - b;
        break;
    case HKS_OPCODE_MUL:
        result = a * b;
        break;
    case HKS_OPCODE_DIV:
        if (b == 0.0f)
            return 0;
        result = a / b;
        break;
    case HKS_OPCODE_MOD:
        if (b == 0.0f)
            return 0;
        result = a - floorf(a / b) * b;
        break;
    case HKS_OPCODE_POW:
        result = powf(a, b);
        break;
    case HKS_OPCODE_UNM:
        result = -a;
        break;
    case HKS_OPCODE_LEN:
        return 0;
    default:
        break;
    }
    left.setNumericValue(result);
    return 1;
}

void CodeGenerator::setLastInstructionLine(unsigned int line) { getTopFun().m_debugLineNumbers.getTop() = line; }

void CodeGenerator::initConstantStringExpression(ExpDescription &expression, InternString *string) {
    new (&expression) ExpDescription(VK, static_cast<int>(resolveConstant(string)), TSTRING, 0);
}

void CodeGenerator::applySelf(ExpDescription &object, ExpDescription &key) {
    fixExpressionToAnyRegister(object);
    freeExpressionTemporary(object);
    const unsigned int function = getTopFun().m_firstFreeReg;
    growStack(2);
    const unsigned int index = transformExpressionToRK(key);
    if (object.m_inferredType == TSTRUCT && index >= 256 && objectType(&getTopFun().m_constants[index & ~256u]) == TSTRING) {
        HksObject name = getTopFun().m_constants[index & ~256u];
        StructResolutionChain chain;
        const StructChainResult result = resolveStructRead(object.m_inferredProto, name.v.str, chain, 1);
        if (result == SLOT_FOUND) {
            if (chain.m_chain.getSize() == 1) {
                appendCodeABC(HKS_OPCODE_SELFSLOT, function, object.getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex());
            } else {
                appendCodeABC(HKS_OPCODE_SELFSLOTMT, function, object.getInfo(), chain.m_chain.getSize() / 3);
                for (unsigned int i = 0; i / 3 < chain.m_chain.getSize() / 3; i += 3) {
                    const unsigned int metaSlot = chain.m_chain[i + 2].m_slot->getSlotPosIndex();
                    int slot = 0;
                    if (chain.m_chain[i].m_slot)
                        slot = chain.m_chain[i].m_slot->getSlotPosIndex();
                    appendCodeABx(HKS_OPCODE_DATA, slot, metaSlot);
                }
                appendCodeABx(HKS_OPCODE_DATA, chain.m_chain[chain.m_chain.getSize() - 1].m_slot->getSlotPosIndex(), 0);
            }
        } else if (result == SLOT_UNREACHABLE) {
            signalSlotUnreadable(object.m_inferredProto, name.v.str);
        } else {
            appendCodeABC(HKS_OPCODE_SELF, function, object.getInfo(), index);
        }
    } else {
        appendCodeABC(HKS_OPCODE_SELF, function, object.getInfo(), index);
    }
    freeExpressionTemporary(key);
    object.setInfo(function);
    object.m_kind = VNONRELOC;
}

void CodeGenerator::indexExpression(ExpDescription &object, ExpDescription &key) {
    object.setAux(transformExpressionToRK(key));
    object.m_kind = VINDEXED;
    if (!m_settings.isEmitStruct())
        return;
    if (object.m_inferredType == TSTRUCT && key.m_kind == VK) {
        HksObject index = getTopFun().m_constants[key.getInfo()];
        object.m_kind = VSLOT;
        object.setStructIndex(index);
        object.setProto(object.m_inferredProto);
        if (objectType(&index) == TSTRING) {
            StructResolutionChain chain;
            if (resolveStructRead(object.m_inferredProto, index.v.str, chain, 0) == SLOT_FOUND && chain.m_isConsistentTypes) {
                object.m_inferredType = chain.m_resultType;
                object.m_inferredProto = chain.m_resultProto;
                return;
            }
        }
    } else if (object.m_inferredType == TSTRUCT && (key.m_kind == VTRUE || key.m_kind == VFALSE || key.m_kind == VKNUM)) {
        object.m_kind = VSLOT;
        HksObject index;
        if (key.m_kind == VTRUE) {
            index.v.native = 1;
            index.t = TBOOLEAN;
        } else if (key.m_kind == VFALSE) {
            index.v.native = 0;
            index.t = TBOOLEAN;
        } else {
            index.v.number = key.getNumericValue();
            index.t = TNUMBER;
        }
        object.setStructIndex(index);
        object.setProto(object.m_inferredProto);
    }
    object.m_inferredType = TNONE;
}

// A register, or a constant with 256 added. Only the first 256 constants have room in an operand.
unsigned int CodeGenerator::transformExpressionToRK(ExpDescription &expression) {
    resolveExpressionToValue(expression);
    switch (expression.m_kind) {
    case VNIL:
    case VTRUE:
    case VFALSE:
    case VKNUM:
        if (getTopFun().m_constants.getSize() <= 255) {
            switch (expression.m_kind) {
            default:
                expression.setInfo(resolveConstantBool(expression.m_kind == VTRUE));
                break;
            case VKNUM:
                expression.setInfo(resolveConstant(expression.getNumericValue()));
                break;
            case VNIL:
                expression.setInfo(resolveConstantNil());
                break;
            }
            expression.m_kind = VK;
            return expression.getInfo() | 256;
        }
        break;
    case VK:
        if (expression.getInfo() <= 255)
            return expression.getInfo() | 256;
        break;
    default:
        break;
    }
    return fixExpressionToAnyRegister(expression);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

// Large requests have a segment of their own.
static void * mmap_alloc(mstate m, size_t nb) {
    size_t mmsize = granularity_align(nb + SIX_SIZE_T_SIZES + CHUNK_ALIGN_MASK);
    if (mmsize > nb) {
        char * mm = (char *)(hks_mmap(m, mmsize));
        if (mm != CMFAIL) {
            size_t offset = align_offset(chunk2mem(mm));
            size_t psize = mmsize - offset - MMAP_FOOT_PAD;
            mchunkptr p = (mchunkptr)(mm + offset);
            p->prev_foot = offset;
            p->head = psize;
            chunk_plus_offset(p, psize)->head = FENCEPOST_HEAD;
            chunk_plus_offset(p, psize + SIZE_T_SIZE)->head = 0;
            if (m->least_addr == 0 || mm < m->least_addr)
                m->least_addr = mm;
            if ((m->footprint += mmsize) > m->max_footprint)
                m->max_footprint = m->footprint;
            return chunk2mem(p);
        }
    }
    return 0;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

unsigned int CodeGenerator::fixExpressionToAnyRegister(ExpDescription &expression) {
    transformToRegister(expression);
    if (expression.m_kind == VNONRELOC) {
        if (!hasJumps(expression))
            return expression.getInfo();
        if (static_cast<unsigned int>(expression.getInfo()) >= getTopFun().m_numActiveLocals) {
            transformJumpyToRegister(expression, expression.getInfo());
            return expression.getInfo();
        }
    }
    fixExpressionToNextRegister(expression);
    return expression.getInfo();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

static mchunkptr mmap_resize(mstate m, mchunkptr oldp, size_t nb) {
    size_t oldsize = chunksize(oldp);
    if (is_small(nb))
        return 0;
    if (oldsize >= nb + SIZE_T_SIZE && (oldsize - nb) <= (mparams.granularity << 1))
        return oldp;
    return 0;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::resolveExpressionToValue(CodeGenerator::ExpDescription &arExpDescription) {
    if (hasJumps(arExpDescription) != 0)
        fixExpressionToAnyRegister(arExpDescription);
    else
        transformToRegister(arExpDescription);
}

void CodeGenerator::initConstantString(ExpDescription &expression, InternString *string) {
    new (&expression) ExpDescription(VK, static_cast<int>(resolveConstant(string)), TSTRING, 0);
}

void CodeGenerator::updateReturnCount(const ExpDescription &expression, int count) {
    if (expression.m_kind == VCALL) {
        unsigned int & instruction = getTopFunInst(expression.getInfo());
        instruction = SET_INSN_ARGC(instruction, count + 1);
    } else if (expression.m_kind == VVARARG) {
        unsigned int & instruction = getTopFunInst(expression.getInfo());
        instruction = SET_INSN_ARGB(instruction, count + 1);
        instruction = SET_INSN_ARGA(instruction, getTopFun().m_firstFreeReg);
        growStack(1);
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

static void init_top(mstate m, mchunkptr p, size_t psize) {
    size_t offset = align_offset(chunk2mem(p));
    p = (mchunkptr)((char *)p + offset);
    psize -= offset;
    m->top = p;
    m->topsize = psize;
    p->head = psize | PINUSE_BIT;
    chunk_plus_offset(p, psize)->head = TOP_FOOT_SIZE;
    m->trim_check = mparams.trim_threshold;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

int CodeGenerator::hasMultipleReturn(const CodeGenerator::ExpDescription &arExpDescription) const {
    return arExpDescription.m_kind >= VCALL && arExpDescription.m_kind <= VVARARG ? 1 : 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

static void init_bins(mstate m) {
    for (bindex_t i = 0; i < NSMALLBINS; ++i) {
        sbinptr bin = smallbin_at(m, i);
        bin->fd = bin->bk = bin;
    }
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::flushList(unsigned int table, unsigned int numElements, int count) {
    const unsigned int block = (numElements - 1) / 50 + 1;
    const int size = count == -1 ? 0 : count;
    if (block <= 511) {
        appendCodeABC(HKS_OPCODE_SETLIST, table, size, block);
    } else {
        if (block >= 0x1ffff)
            signalError("Attempt to initialize a table with too many array literals. Please split into multiple statements.");
        appendCodeABC(HKS_OPCODE_SETLIST, table, size, 0);
        appendCodeABx(HKS_OPCODE_DATA, 0, block);
    }
    getTopFun().m_firstFreeReg = table + 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

// The new segment ends where an old one begins: the request is served from its first chunk.
static void * prepend_alloc(mstate m, char *newbase, char *oldbase, size_t nb) {
    mchunkptr p = align_as_chunk(newbase);
    mchunkptr oldfirst = align_as_chunk(oldbase);
    size_t psize = (char *)oldfirst - (char *)p;
    mchunkptr q = chunk_plus_offset(p, nb);
    size_t qsize = psize - nb;
    set_size_and_pinuse_of_inuse_chunk(p, nb);
    if (oldfirst == m->top) {
        size_t tsize = m->topsize += qsize;
        m->top = q;
        q->head = tsize | PINUSE_BIT;
    } else if (oldfirst == m->dv) {
        size_t dsize = m->dvsize += qsize;
        m->dv = q;
        set_size_and_pinuse_of_free_chunk(q, dsize);
    } else {
        if (!is_inuse(oldfirst)) {
            size_t nsize = chunksize(oldfirst);
            unlink_chunk(m, oldfirst, nsize);
            oldfirst = chunk_plus_offset(oldfirst, nsize);
            qsize += nsize;
        }
        set_free_with_pinuse(q, qsize, oldfirst);
        insert_chunk(m, q, qsize);
    }
    return chunk2mem(p);
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::freeTempRegister(unsigned int auiValue) {
    if ((auiValue & 0x100) == 0 && auiValue >= getTopFun().m_numActiveLocals)
        --getTopFun().m_firstFreeReg;
}

void CodeGenerator::freeExpressionTemporary(ExpDescription &expression) {
    if (expression.m_kind == VNONRELOC)
        freeTempRegister(expression.getInfo());
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

// The description of the old segment goes to its end, with fence posts behind it.
static void add_segment(mstate m, char *tbase, size_t tsize, flag_t mmapped) {
    char * old_top = (char *)m->top;
    msegmentptr oldsp = segment_holding(m, old_top);
    char * old_end = oldsp->base + oldsp->size;
    size_t ssize = pad_request(sizeof(malloc_segment));
    char * rawsp = old_end - (ssize + FOUR_SIZE_T_SIZES + CHUNK_ALIGN_MASK);
    size_t offset = align_offset(chunk2mem(rawsp));
    char * asp = rawsp + offset;
    char * csp = (asp < (old_top + MIN_CHUNK_SIZE)) ? old_top : asp;
    mchunkptr sp = (mchunkptr)csp;
    msegmentptr ss = (msegmentptr)(chunk2mem(sp));
    mchunkptr tnext = chunk_plus_offset(sp, ssize);
    mchunkptr p = tnext;
    init_top(m, (mchunkptr)tbase, tsize - TOP_FOOT_SIZE);
    set_size_and_pinuse_of_inuse_chunk(sp, ssize);
    *ss = m->seg;
    m->seg.base = tbase;
    m->seg.size = tsize;
    m->seg.sflags = mmapped;
    m->seg.next = ss;
    for (;;) {
        mchunkptr nextp = chunk_plus_offset(p, SIZE_T_SIZE);
        p->head = FENCEPOST_HEAD;
        if ((char *)(&(nextp->head)) < old_end)
            p = nextp;
        else
            break;
    }
    if (csp != old_top) {
        mchunkptr q = (mchunkptr)old_top;
        size_t psize = csp - old_top;
        mchunkptr tn = chunk_plus_offset(q, psize);
        set_free_with_pinuse(q, psize, tn);
        insert_chunk(m, q, psize);
    }
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::setOneReturn(ExpDescription &expression) {
    if (expression.m_kind == VCALL) {
        expression.m_kind = VNONRELOC;
        expression.setInfo(GET_OPERAND_A(getTopFunInst(expression.getInfo())));
    } else if (expression.m_kind == VVARARG) {
        unsigned int & instruction = getTopFunInst(expression.getInfo());
        getTopFunInst(expression.getInfo()) = SET_INSN_ARGB(instruction, 2);
        expression.m_kind = VRELOCABLE;
    }
}

void CodeGenerator::transformToAnyRegister(CodeGenerator::ExpDescription &arExpDescription) {
    if (arExpDescription.m_kind != VNONRELOC) {
        growStack(1);
        transformToRegister(arExpDescription, getTopFun().m_firstFreeReg - 1);
    }
}

// From what an expression means to an instruction that loads its value, whose register is still open.
void CodeGenerator::transformToRegister(ExpDescription &expression) {
    switch (expression.m_kind) {
    case VLOCAL:
        expression.m_kind = VNONRELOC;
        break;
    case VUPVAL:
        expression.setInfo(appendCodeABC(HKS_OPCODE_GETUPVAL, 0, expression.getInfo(), 0));
        expression.m_kind = VRELOCABLE;
        break;
    case VGLOBAL:
        if (!m_settings._isHksGlobalMemoTestingMode()) {
            const unsigned int constant = expression.getInfo();
            expression.setInfo(appendCodeABx(m_settings.isGlobalMemoization() ? HKS_OPCODE_GETGLOBAL_MEM : HKS_OPCODE_GETGLOBAL, 0, constant));
            appendCodeABx(HKS_OPCODE_DATA, 20, resolveMemoSlot(constant));
        } else {
            expression.setInfo(appendCodeABx(HKS_OPCODE_GETGLOBAL, 0, expression.getInfo()));
        }
        expression.m_kind = VRELOCABLE;
        break;
    case VSLOT: {
        freeTempRegister(expression.getInfo());
        freeTempRegister(expression.getAux());
        HksObject key = expression.getStructIndex();
        if (objectType(&key) == TSTRING) {
            StructResolutionChain chain;
            const StructChainResult result = resolveStructRead(expression.getProto(), key.v.str, chain, 1);
            if (result == SLOT_FOUND) {
                if (chain.m_chain.getSize() == 1) {
                    expression.setInfo(appendCodeABC(HKS_OPCODE_GETSLOT, 0, expression.getInfo(), chain.m_chain[0].m_slot->getSlotPosIndex()));
                } else {
                    expression.setInfo(appendCodeABC(HKS_OPCODE_GETSLOTMT, 0, expression.getInfo(), chain.m_chain.getSize() / 3));
                    for (unsigned int i = 0; i / 3 < chain.m_chain.getSize() / 3; i += 3) {
                        const unsigned int metaSlot = chain.m_chain[i + 2].m_slot->getSlotPosIndex();
                        int slot = 0;
                        if (chain.m_chain[i].m_slot)
                            slot = chain.m_chain[i].m_slot->getSlotPosIndex();
                        appendCodeABx(HKS_OPCODE_DATA, slot, metaSlot);
                    }
                    appendCodeABx(HKS_OPCODE_DATA, chain.m_chain[chain.m_chain.getSize() - 1].m_slot->getSlotPosIndex(), 0);
                }
            } else if (result == SLOT_UNREACHABLE) {
                signalSlotUnreadable(expression.getProto(), key.v.str);
            } else {
                expression.setInfo(appendCodeABC(HKS_OPCODE_GETTABLE, 0, expression.getInfo(), expression.getAux()));
                appendCodeABx(HKS_OPCODE_DATA, 0, 0);
                appendCodeABx(HKS_OPCODE_DATA, 0, 0);
            }
        } else {
            expression.setInfo(appendCodeABC(HKS_OPCODE_GETTABLE, 0, expression.getInfo(), expression.getAux()));
            appendCodeABx(HKS_OPCODE_DATA, 0, 0);
            appendCodeABx(HKS_OPCODE_DATA, 0, 0);
        }
        expression.m_kind = VRELOCABLE;
        break;
    }
    case VINDEXED:
        freeTempRegister(expression.getAux());
        freeTempRegister(expression.getInfo());
        expression.setInfo(appendCodeABC(HKS_OPCODE_GETTABLE, 0, expression.getInfo(), expression.getAux()));
        appendCodeABx(HKS_OPCODE_DATA, 0, 0);
        appendCodeABx(HKS_OPCODE_DATA, 0, 0);
        expression.m_kind = VRELOCABLE;
        break;
    case VCALL:
    case VVARARG:
    case VINTRINSIC:
        setOneReturn(expression);
        break;
    default:
        break;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

static void * sys_alloc(mstate m, size_t nb) {
    char * tbase = CMFAIL;
    size_t tsize = 0;
    flag_t mmap_flag = 0;
    ensure_initialization();
    if (use_mmap(m) && nb >= mparams.mmap_threshold && m->topsize != 0) {
        void * mem = mmap_alloc(m, nb);
        if (mem != 0)
            return mem;
    }
    if (tbase == CMFAIL) {
        size_t rsize = granularity_align(nb + SYS_ALLOC_PADDING);
        if (rsize > nb) {
            char * mp = (char *)(hks_mmap(m, rsize));
            if (mp != CMFAIL) {
                tbase = mp;
                tsize = rsize;
                mmap_flag = USE_MMAP_BIT;
            }
        }
    }
    if (tbase != CMFAIL) {
        if ((m->footprint += tsize) > m->max_footprint)
            m->max_footprint = m->footprint;
        if (!is_initialized(m)) {
            if (m->least_addr == 0 || tbase < m->least_addr)
                m->least_addr = tbase;
            m->seg.base = tbase;
            m->seg.size = tsize;
            m->seg.sflags = mmap_flag;
            m->magic = mparams.magic;
            m->release_checks = MAX_RELEASE_CHECK_RATE;
            init_bins(m);
            mchunkptr mn = next_chunk(mem2chunk(m));
            init_top(m, mn, (size_t)((tbase + tsize) - (char *)mn) - TOP_FOOT_SIZE);
        } else {
            msegmentptr sp = &m->seg;
            while (sp != 0 && tbase != sp->base + sp->size)
                sp = sp->next;
            if (sp != 0 && !is_extern_segment(sp) && (sp->sflags & USE_MMAP_BIT) == mmap_flag && segment_holds(sp, m->top)) {
                sp->size += tsize;
                init_top(m, m->top, m->topsize + tsize);
            } else {
                if (tbase < m->least_addr)
                    m->least_addr = tbase;
                sp = &m->seg;
                while (sp != 0 && sp->base != tbase + tsize)
                    sp = sp->next;
                if (sp != 0 && !is_extern_segment(sp) && (sp->sflags & USE_MMAP_BIT) == mmap_flag) {
                    char * oldbase = sp->base;
                    sp->base = tbase;
                    sp->size += tsize;
                    return prepend_alloc(m, tbase, oldbase, nb);
                }
                add_segment(m, tbase, tsize, mmap_flag);
            }
        }
        if (nb < m->topsize) {
            size_t rsize = m->topsize -= nb;
            mchunkptr p = m->top;
            mchunkptr r = m->top = chunk_plus_offset(p, nb);
            r->head = rsize | PINUSE_BIT;
            set_size_and_pinuse_of_inuse_chunk(p, nb);
            return chunk2mem(p);
        }
    }
    return 0;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::transformToRegister(ExpDescription &expression, unsigned int target) {
    transformToRegister(expression);
    switch (expression.m_kind) {
    case VNIL:
        appendCodeNIL(target, 1);
        break;
    case VTRUE:
    case VFALSE:
        appendCodeABC(HKS_OPCODE_LOADBOOL, target, expression.m_kind == VTRUE, 0);
        break;
    case VK:
        appendCodeABx(HKS_OPCODE_LOADK, target, expression.getInfo());
        break;
    case VKNUM:
        appendCodeABx(HKS_OPCODE_LOADK, target, resolveConstant(expression.getNumericValue()));
        break;
    case VRELOCABLE: {
        unsigned int & instruction = getTopFunInst(expression.getInfo());
        instruction = SET_INSN_ARGA(instruction, target);
        break;
    }
    case VNONRELOC:
    case VINTRINSIC:
        if (target != expression.getInfo())
            appendCodeABC(HKS_OPCODE_MOVE, target, expression.getInfo(), 0);
        break;
    default:
        return;
    }
    expression.setInfo(target);
    expression.m_kind = VNONRELOC;
}

unsigned int CodeGenerator::checkStackGrownBy(unsigned int auiValue) {
    unsigned int uiFirstFreeReg = getTopFun().m_firstFreeReg;
    if (auiValue + uiFirstFreeReg > getTopFun().m_maxStackSize) {
        if (auiValue + uiFirstFreeReg >= 200)
            signalError("Function or expression requires too many registers (too complex).");
        CodeGenerator::FunctionGenerationState &kTopFun = getTopFun();
        kTopFun.m_maxStackSize = auiValue + uiFirstFreeReg;
        return kTopFun.m_maxStackSize;
    }
    return auiValue + uiFirstFreeReg;
}

unsigned int CodeGenerator::growStack(unsigned int auiValue) {
    unsigned int uiCheckStackGrownBy = checkStackGrownBy(auiValue);
    getTopFun().m_firstFreeReg = uiCheckStackGrownBy;
    return uiCheckStackGrownBy;
}

void CodeGenerator::fixExpressionToNextRegister(CodeGenerator::ExpDescription &arExpDescription) {
    transformToRegister(arExpDescription);
    freeExpressionTemporary(arExpDescription);
    transformJumpyToRegister(arExpDescription, growStack(1) - 1);
}

void CodeGenerator::transformJumpyToRegister(ExpDescription &expression, unsigned int target) {
    transformToRegister(expression, target);
    if (expression.m_kind == VJMP)
        concatJumpLists(expression.m_trueExitsJumpList, expression.getInfo());
    if (hasJumps(expression)) {
        int loadFalse = -1;
        int loadTrue = -1;
        if (checkNeedsValue(expression.m_trueExitsJumpList) || checkNeedsValue(expression.m_falseExitsJumpList)) {
            const int skip = expression.m_kind == VJMP ? -1 : appendCodeJump();
            loadFalse = emitLabelledLoadbool(target, 0, 1);
            loadTrue = emitLabelledLoadbool(target, 1, 0);
            patchJumpsToHere(skip);
        }
        const int end = emitCurrentLabel();
        patchJumpListAux(expression.m_falseExitsJumpList, end, target, loadFalse);
        patchJumpListAux(expression.m_trueExitsJumpList, end, target, loadTrue);
    }
    expression.m_trueExitsJumpList = -1;
    expression.m_falseExitsJumpList = -1;
    expression.setInfo(target);
    expression.m_kind = VNONRELOC;
}

void CodeGenerator::checkCondition(int aiValue, const char *apString) {
    if (aiValue == 0)
        signalError(apString);
}

HksDynamicDestructVector<CodeGenerator::ExpDescription, 8, 2> &CodeGenerator::getExpStack() const {
    return getTopFun().m_expressionStack;
}

CodeGenerator::ExpDescription & CodeGenerator::getTopExp() const { return getExpStack().getTop(); }

CodeGenerator::FunctionGenerationState & CodeGenerator::getTopFun() const { return m_fungenStack.getTop(); }

unsigned int & CodeGenerator::getTopFunInst(const unsigned int index) const { return getTopFun().m_instructions[index].code; }

CodeGenerator::BlockState & CodeGenerator::getTopBlock() const { return m_fungenStack.getTop().m_localBlocks.getTop(); }

void CodeGenerator::enterBlock(const int isBreakable) {
    new (&getTopFun().m_localBlocks.increment()) BlockState(isBreakable, static_cast<unsigned short>(getTopFun().m_numActiveLocals));
}

void CodeGenerator::leaveBlock() {
    BlockState & block = getTopFun().m_localBlocks.pop();
    removeBlockVars(block.m_numActVars);
    if (block.m_hasUpvals)
        appendCodeABC(HKS_OPCODE_CLOSE, block.m_numActVars, 0, 0);
    FunctionGenerationState & function = getTopFun();
    getTopFun().m_firstFreeReg = function.m_numActiveLocals;
    patchJumpsToHere(block.m_breakList);
}

void CodeGenerator::onEnterBlock(int aiValue) {
    enterBlock(aiValue);
}

void CodeGenerator::onLeaveBlock() {
    leaveBlock();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

// The smallest chunk that is large enough, from the trees.
static void * tmalloc_large(mstate m, size_t nb) {
    tchunkptr v = 0;
    size_t rsize = 0 - nb;
    tchunkptr t;
    bindex_t idx;
    compute_tree_index(nb, idx);
    if ((t = *treebin_at(m, idx)) != 0) {
        size_t sizebits = nb << leftshift_for_tree_index(idx);
        tchunkptr rst = 0;
        for (;;) {
            tchunkptr rt;
            size_t trem = chunksize(t) - nb;
            if (trem < rsize) {
                v = t;
                if ((rsize = trem) == 0)
                    break;
            }
            rt = t->child[1];
            t = t->child[(sizebits >> (SIZE_T_BITSIZE - SIZE_T_ONE)) & 1];
            if (rt != 0 && rt != t)
                rst = rt;
            if (t == 0) {
                t = rst;
                break;
            }
            sizebits <<= 1;
        }
    }
    if (t == 0 && v == 0) {
        binmap_t leftbits = left_bits(idx2bit(idx)) & m->treemap;
        if (leftbits != 0) {
            bindex_t i;
            binmap_t leastbit = least_bit(leftbits);
            compute_bit2idx(leastbit, i);
            t = *treebin_at(m, i);
        }
    }
    while (t != 0) {
        size_t trem = chunksize(t) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
        t = leftmost_child(t);
    }
    if (v != 0 && rsize < (size_t)(m->dvsize - nb)) {
        mchunkptr r = chunk_plus_offset(v, nb);
        unlink_large_chunk(m, v);
        if (rsize < MIN_CHUNK_SIZE) {
            set_inuse_and_pinuse(v, (rsize + nb));
        } else {
            set_size_and_pinuse_of_inuse_chunk(v, nb);
            set_size_and_pinuse_of_free_chunk(r, rsize);
            insert_chunk(m, r, rsize);
        }
        return chunk2mem(v);
    }
    return 0;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

unsigned int CodeGenerator::appendCode(unsigned int instruction, unsigned int line) {
    dischargeCurrentJumps();
    const unsigned int pc = getTopFun().m_instructions.getSize();
    getTopFun().m_instructions.getNextPlace()->code = instruction;
    getTopFun().m_instructions.increment();
    getTopFun().m_debugLineNumbers.push(line);
    return pc;
}

void CodeGenerator::appendReturn(unsigned int auiValue, unsigned int auiValue2) {
    appendCodeABC(HKS_OPCODE_RETURN, auiValue, auiValue2 + 1, 0);
}

unsigned int CodeGenerator::appendCodeAsBx(Opcode op, int a, int sbx) { return appendCode(BUILD_INSN_ASBX(op, a, sbx), m_stateInterface->getLastLine()); }

unsigned int CodeGenerator::appendCodeABx(Opcode op, int a, unsigned int bx) { return appendCode(BUILD_INSN_ABX(op, a, bx), m_stateInterface->getLastLine()); }

unsigned int CodeGenerator::appendCodeLiteral(unsigned int auiValue) {
    return appendCode(auiValue, m_stateInterface->getLastLine());
}

unsigned int CodeGenerator::appendCodeABC(Opcode op, int a, int b, int c) { return appendCode(BUILD_INSN_ABC(op, a, b, c), m_stateInterface->getLastLine()); }

// Two instructions for registers that touch each other become one.
void CodeGenerator::appendCodeNIL(unsigned int first, unsigned int count) {
    FunctionGenerationState & function = getTopFun();
    const int pc = function.m_instructions.getSize();
    if (pc > function.m_lastJumpTarget && pc != 0) {
        unsigned int & previous = function.m_instructions[pc - 1].code;
        if (GET_OPCODE(previous) == HKS_OPCODE_LOADNIL) {
            const unsigned int from = GET_OPERAND_A(previous);
            const unsigned int to = GET_OPERAND_B(previous);
            if (from <= first && first <= to + 1) {
                if (first + count - 1 > to)
                    previous = SET_INSN_ARGB(previous, first + count - 1);
                return;
            }
        }
    }
    appendCodeABC(HKS_OPCODE_LOADNIL, first, first + count - 1, 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

static void * tmalloc_small(mstate m, size_t nb) {
    tchunkptr t, v;
    size_t rsize;
    bindex_t i;
    binmap_t leastbit = least_bit(m->treemap);
    compute_bit2idx(leastbit, i);
    v = t = *treebin_at(m, i);
    rsize = chunksize(t) - nb;
    while ((t = leftmost_child(t)) != 0) {
        size_t trem = chunksize(t) - nb;
        if (trem < rsize) {
            rsize = trem;
            v = t;
        }
    }
    mchunkptr r = chunk_plus_offset(v, nb);
    unlink_large_chunk(m, v);
    if (rsize < MIN_CHUNK_SIZE) {
        set_inuse_and_pinuse(v, (rsize + nb));
    } else {
        set_size_and_pinuse_of_inuse_chunk(v, nb);
        set_size_and_pinuse_of_free_chunk(r, rsize);
        replace_dv(m, r, rsize);
    }
    return chunk2mem(v);
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

unsigned int CodeGenerator::internLocalVariable(InternString *name) {
    FunctionGenerationState & function = getTopFun();
    Method::LocalInfo * info = function.m_localVarsDebugInfo.getNextPlace();
    info->name = name;
    info->start_pc = 0;
    info->end_pc = 0;
    function.m_localVarsDebugInfo.increment();
    return function.m_localVarsDebugInfo.getSize() - 1;
}

void CodeGenerator::createLocalVariable(const char *name, const unsigned int offset, HksObjectType type, const StructProto *proto) {
    const unsigned __int64 length = strlen(name);
    createLocalVariable(m_state->m_global->m_stringTable.internPinned(m_state, name, length), offset, type, proto);
}

void CodeGenerator::createLocalVariable(InternString *name, const unsigned int offset, HksObjectType type, const StructProto *proto) {
    FunctionGenerationState & function = getTopFun();
    checkLimit(function.m_numActiveLocals + 1 + offset, 200, "local variables");
    if (function.m_localVars.getSize() <= function.m_numActiveLocals + offset) {
        function.m_localVars.increment();
        function.m_localVarsTyping.increment();
    }
    function.m_localVars[function.m_numActiveLocals + offset] = static_cast<unsigned short>(internLocalVariable(name));
    FunctionGenerationState::TypeInfo typing;
    if (type != TNONE) {
        typing.m_type = type;
        typing.m_isStaticType = 1;
        if (type == TSTRUCT)
            typing.m_proto = proto;
    }
    function.m_localVarsTyping[function.m_numActiveLocals + offset] = typing;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

static void * internal_realloc(mstate m, void *oldmem, size_t bytes) {
    if (bytes >= MAX_REQUEST)
        return 0;
    mchunkptr oldp = mem2chunk(oldmem);
    size_t oldsize = chunksize(oldp);
    mchunkptr next = chunk_plus_offset(oldp, oldsize);
    mchunkptr newp = 0;
    void * extra = 0;
    size_t nb = request2size(bytes);
    if (is_mmapped(oldp)) {
        newp = mmap_resize(m, oldp, nb);
    } else if (oldsize >= nb) {
        size_t rsize = oldsize - nb;
        newp = oldp;
        if (rsize >= MIN_CHUNK_SIZE) {
            mchunkptr remainder = chunk_plus_offset(newp, nb);
            set_inuse(newp, nb);
            set_inuse_and_pinuse(remainder, rsize);
            extra = chunk2mem(remainder);
        }
    } else if (next == m->top && oldsize + m->topsize > nb) {
        size_t newsize = oldsize + m->topsize;
        size_t newtopsize = newsize - nb;
        mchunkptr newtop = chunk_plus_offset(oldp, nb);
        set_inuse(oldp, nb);
        newtop->head = newtopsize | PINUSE_BIT;
        m->top = newtop;
        m->topsize = newtopsize;
        newp = oldp;
    }
    if (newp != 0) {
        if (extra != 0)
            hks_mspace_free(m, extra);
        return chunk2mem(newp);
    }
    void * newmem = hks_mspace_malloc(m, bytes);
    if (newmem != 0) {
        size_t oc = oldsize - overhead_for(oldp);
        memcpy(newmem, oldmem, (oc < bytes) ? oc : bytes);
        hks_mspace_free(m, oldmem);
    }
    return newmem;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::removeBlockVars(unsigned int numActive) {
    for (int i = getTopFun().m_numActiveLocals - numActive - 1; i >= 0; --i) {
        const int pc = getTopFun().m_instructions.getSize();
        getTopFun().m_localVarsDebugInfo[getTopFun().m_localVars[numActive + i]].end_pc = pc;
    }
    getTopFun().m_numActiveLocals = numActive;
}

void CodeGenerator::updateBlockVars(unsigned int count) {
    FunctionGenerationState & function = getTopFun();
    const int pc = function.m_instructions.getSize();
    for (unsigned int i = 0; i < count; ++i)
        function.m_localVarsDebugInfo[function.m_localVars[function.m_numActiveLocals + i]].start_pc = pc;
    function.m_numActiveLocals += count;
}

int CodeGenerator::FunctionGenerationState::findLocalVar(InternString *name) {
    for (int i = m_numActiveLocals - 1; i >= 0; --i) {
        if (m_localVarsDebugInfo[m_localVars[i]].name == name)
            return i;
    }
    return -1;
}

void CodeGenerator::checkLimit(unsigned int auiValue, unsigned int auiValue2, const char *apString) {
    if (auiValue > auiValue2)
        signalLimitExceeded(auiValue2, apString);
}

void CodeGenerator::signalLimitExceeded(unsigned int limit, const char *what) {
    char message[256];
    if (getTopFun().m_lineDefined == 0)
        hkss_stringPrint(message, sizeof(message), "Main function has more than %i %s", limit, what);
    else
        hkss_stringPrint(message, sizeof(message), "Function at line %i has more than %i %s", getTopFun().m_lineDefined, limit, what);
    signalError(message);
}

unsigned int CodeGenerator::FunctionGenerationState::resolveUpvalue(InternString *name, ExpDescription &expression) {
    for (HksDynamicVector<UpvalueDescription, 8, 2>::iterator it = m_upvalues.getStartIterator(); it.getValue(); it.next()) {
        if (it.getValue()->m_isLocal == (expression.m_kind == VLOCAL) && it.getValue()->m_index == expression.getInfo())
            return it.getIndex();
    }
    new (m_upvalues.getNextPlace()) UpvalueDescription(name, expression.m_kind == VLOCAL, expression.getInfo());
    m_upvalues.increment();
    return m_upvalues.getSize() - 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

size_t hks_dlmalloc_usable_size(void *mem) {
    if (mem != 0) {
        mchunkptr p = mem2chunk(mem);
        if (is_inuse(p))
            return chunksize(p) - overhead_for(p);
    }
    return 0;
}

// The space describes itself at the beginning of its first segment.
static mstate init_user_mstate(char *tbase, size_t tsize) {
    size_t msize = pad_request(sizeof(malloc_state));
    mchunkptr mn;
    mchunkptr msp = align_as_chunk(tbase);
    mstate m = (mstate)(chunk2mem(msp));
    memset(m, 0, msize);
    msp->head = (msize | INUSE_BITS);
    m->seg.base = m->least_addr = tbase;
    m->seg.size = m->footprint = m->max_footprint = tsize;
    m->magic = mparams.magic;
    m->release_checks = MAX_RELEASE_CHECK_RATE;
    m->mflags = mparams.default_mflags;
    m->hksAllocator = 0;
    m->hksAllocatorUserdata = 0;
    m->hksBase = 0;
    m->hksCurrentSize = msize;
    m->hks_size = tsize;
    disable_contiguous(m);
    init_bins(m);
    mn = next_chunk(mem2chunk(m));
    init_top(m, mn, (size_t)((tbase + tsize) - (char *)mn) - TOP_FOOT_SIZE);
    return m;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

// Nil cannot be a key, so the table itself stands for it.
unsigned int CodeGenerator::resolveConstantNil() {
    HksObject constant;
    constant.v.table = getTopFun().m_constantsHash;
    constant.t = TTABLE;
    return resolveConstant(&constant);
}

unsigned int CodeGenerator::resolveConstantBool(int aiValue) {
    HksObject kHksObject;
    kHksObject.t = 1;
    kHksObject.v.native = aiValue;
    return resolveConstant(&kHksObject);
}

unsigned int CodeGenerator::resolveConstant(const float value) {
    HksObject constant;
    constant.v.number = value;
    constant.t = TNUMBER;
    return resolveConstant(&constant);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

void * hks_create_mspace_with_base(void *base, size_t capacity, int) {
    mstate m = 0;
    size_t msize = pad_request(sizeof(malloc_state));
    ensure_initialization();
    if (capacity > msize + TOP_FOOT_SIZE && capacity < 0 - (msize + TOP_FOOT_SIZE + mparams.page_size)) {
        m = init_user_mstate((char *)base, capacity);
        m->seg.sflags = EXTERN_BIT;
    }
    return m;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

unsigned int CodeGenerator::resolveConstant(InternString *apInternString) {
    HksObject kHksObject;
    kHksObject.t = 4;
    kHksObject.v.cClosure = reinterpret_cast<cclosure *>(apInternString);
    return resolveConstant(&kHksObject);
}

unsigned int CodeGenerator::resolveConstant(const HksObject *constant) {
    HksObject index = getTopFun().m_constantsHash->getValue(constant);
    if (objectType(&index) == TNUMBER)
        return index.v.native;
    unsigned int place;
    if (objectType(constant) == TTABLE) {
        index.t = TNIL;
        place = getTopFun().m_constants.push(index);
    } else {
        place = getTopFun().m_constants.push(*constant);
    }
    HksObject value;
    value.v.ptr = reinterpret_cast<void *>(static_cast<unsigned __int64>(place));
    value.t = TNUMBER;
    getTopFun().m_constantsHash->tableInsert(m_state, constant, &value);
    return place;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

size_t hks_destroy_mspace(void *msp) {
    size_t freed = 0;
    mstate ms = (mstate)msp;
    msegmentptr sp = &ms->seg;
    while (sp != 0) {
        char * base = sp->base;
        size_t size = sp->size;
        flag_t flag = sp->sflags;
        sp = sp->next;
        if ((flag & USE_MMAP_BIT) && !(flag & EXTERN_BIT) && hks_unmap(ms, base, size) == 0)
            freed += size;
    }
    return freed;
}

static void * hks_mspace_malloc(void *msp, size_t bytes) {
    mstate ms = (mstate)msp;
    size_t nb;
    if (bytes <= MAX_SMALL_REQUEST) {
        bindex_t idx;
        binmap_t smallbits;
        nb = (bytes < MIN_REQUEST) ? MIN_CHUNK_SIZE : pad_request(bytes);
        idx = small_index(nb);
        smallbits = ms->smallmap >> idx;

        if ((smallbits & 0x3U) != 0) {
            // A bin whose chunks are exactly as large as they have to be, or eight bytes larger
            mchunkptr b, p;
            idx += ~smallbits & 1;
            b = smallbin_at(ms, idx);
            p = b->fd;
            unlink_first_small_chunk(ms, b, p, idx);
            set_inuse_and_pinuse(p, small_index2size(idx));
            return chunk2mem(p);
        } else if (nb > ms->dvsize) {
            if (smallbits != 0) {
                mchunkptr b, p, r;
                size_t rsize;
                bindex_t i;
                binmap_t leftbits = (smallbits << idx) & left_bits(idx2bit(idx));
                binmap_t leastbit = least_bit(leftbits);
                compute_bit2idx(leastbit, i);
                b = smallbin_at(ms, i);
                p = b->fd;
                unlink_first_small_chunk(ms, b, p, i);
                rsize = small_index2size(i) - nb;
                if (rsize < MIN_CHUNK_SIZE) {
                    set_inuse_and_pinuse(p, small_index2size(i));
                } else {
                    set_size_and_pinuse_of_inuse_chunk(p, nb);
                    r = chunk_plus_offset(p, nb);
                    set_size_and_pinuse_of_free_chunk(r, rsize);
                    replace_dv(ms, r, rsize);
                }
                return chunk2mem(p);
            } else if (ms->treemap != 0) {
                void * mem = tmalloc_small(ms, nb);
                if (mem != 0)
                    return mem;
            }
        }
    } else if (bytes >= MAX_REQUEST) {
        nb = MAX_SIZE_T;
    } else {
        nb = pad_request(bytes);
        if (ms->treemap != 0) {
            void * mem = tmalloc_large(ms, nb);
            if (mem != 0)
                return mem;
        }
    }

    if (nb <= ms->dvsize) {
        size_t rsize = ms->dvsize - nb;
        mchunkptr p = ms->dv;
        if (rsize >= MIN_CHUNK_SIZE) {
            mchunkptr r = ms->dv = chunk_plus_offset(p, nb);
            ms->dvsize = rsize;
            set_size_and_pinuse_of_free_chunk(r, rsize);
            set_size_and_pinuse_of_inuse_chunk(p, nb);
        } else {
            size_t dvs = ms->dvsize;
            ms->dvsize = 0;
            ms->dv = 0;
            set_inuse_and_pinuse(p, dvs);
        }
        return chunk2mem(p);
    } else if (nb < ms->topsize) {
        size_t rsize = ms->topsize -= nb;
        mchunkptr p = ms->top;
        mchunkptr r = ms->top = chunk_plus_offset(p, nb);
        r->head = rsize | PINUSE_BIT;
        set_size_and_pinuse_of_inuse_chunk(p, nb);
        return chunk2mem(p);
    }

    return sys_alloc(ms, nb);
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

// Two constants in a row where the interpreter keeps the place of a global.
unsigned int CodeGenerator::resolveMemoSlot(unsigned int constant) {
    FunctionGenerationState & function = getTopFun();
    HksObject key;
    key.v.ptr = reinterpret_cast<void *>(static_cast<unsigned __int64>(constant));
    key.t = TLIGHTUSERDATA;
    {
        HksObject index = function.m_constantsHash->getValue(&key);
        if (RegType(index) == TLIGHTUSERDATA)
            return index.v.native;
    }
    HksObject nil;
    nil.t = TNIL;
    const unsigned int place = getTopFun().m_constants.push(nil);
    getTopFun().m_constants.push(nil);
    HksObject value;
    value.v.ptr = reinterpret_cast<void *>(static_cast<unsigned __int64>(place));
    HashTable * constantsHash = function.m_constantsHash;
    value.t = TLIGHTUSERDATA;
    constantsHash->tableInsert(m_state, &key, &value);
    return place;
}

// A variable of this function. When it is for a function inside, its block has to close the upvalue at its end.
CodeGenerator::ExpressionKind CodeGenerator::FunctionGenerationState::resolveVariable(InternString *name, ExpDescription &expression, int isOwn) {
    const int variable = findLocalVar(name);
    if (variable >= 0) {
        const TypeInfo & type = m_localVarsTyping[variable];
        new (&expression) ExpDescription(VLOCAL, variable, type.m_type, type.m_proto);
        if (!isOwn) {
            HksDynamicVector<BlockState, 16, 2>::iterator it = m_localBlocks.getEndIterator();
            while (it.getValue() && it.getValue()->m_numActVars > variable)
                it.prev();
            if (it.getValue())
                it.getValue()->m_hasUpvals = 1;
        }
        return VLOCAL;
    }
    return VVOID;
}

void CodeGenerator::resolveVariable(InternString *name, ExpDescription &expression) {
    expression.m_data.d.m_intrinsicType = HKS_NO_INTRINSIC;
    HksDynamicVector<FunctionGenerationState, 4, 4>::iterator it = m_fungenStack.getEndIterator();
    ExpressionKind kind = it.getValue()->resolveVariable(name, expression, 1);
    while (kind == VVOID) {
        it.prev();
        if (!it.getValue()) {
            new (&expression) ExpDescription(VGLOBAL, resolveConstant(name));
            return;
        }
        kind = it.getValue()->resolveVariable(name, expression, 0);
    }
    // Every function between the owner and this one needs the upvalue.
    if (&m_fungenStack.getTop() != it.getValue()) {
        while (it.next()) {
            const unsigned int index = it.getValue()->resolveUpvalue(name, expression);
            expression.m_kind = VUPVAL;
            expression.setInfo(index);
        }
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

void * hks_mspace_realloc(void *msp, void *oldmem, size_t bytes) {
    if (oldmem == 0)
        return hks_mspace_malloc(msp, bytes);
    return internal_realloc((mstate)msp, oldmem, bytes);
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

int CodeGenerator::emitCurrentLabel() {
    FunctionGenerationState & function = getTopFun();
    getTopFun().m_lastJumpTarget = function.m_instructions.getSize();
    return getTopFun().m_instructions.getSize();
}

int CodeGenerator::isTestOpcode(const Opcode op) const {
    return op == HKS_OPCODE_TEST || op == HKS_OPCODE_EQ || op == HKS_OPCODE_EQ_BK || op == HKS_OPCODE_TFORLOOP || op == HKS_OPCODE_LT || op == HKS_OPCODE_LT_BK ||
           op == HKS_OPCODE_LE || op == HKS_OPCODE_LE_BK || op == HKS_OPCODE_TESTSET;
}

unsigned int * CodeGenerator::getJumpControlInstruction(unsigned int pc) {
    if (pc >= 1 && isTestOpcode(static_cast<Opcode>(GET_OPCODE(getTopFunInst(pc - 1)))))
        return &getTopFunInst(pc - 1);
    return &getTopFunInst(pc);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

size_t mspace_footprint(void *msp) { return ((mstate)msp)->footprint; }

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::invertJump(ExpDescription &expression) {
    unsigned int * instruction = getJumpControlInstruction(expression.getInfo());
    *instruction = SET_INSN_ARGA(*instruction, static_cast<unsigned char>(*instruction) == 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

size_t mspace_max_footprint(void *msp) { return ((mstate)msp)->max_footprint; }

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

int CodeGenerator::getJumpTarget(unsigned int pc) {
    const int offset = GET_OPERAND_Bx(getTopFunInst(pc)) - 0xffff;
    if (offset == -1)
        return -1;
    return pc + 1 + offset;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

// More pages, if the owner of the space allows it.
void * hks_mmap(malloc_state *m, size_t size) {
    if (m->hksOutOfMemory(m, size) >= size) {
        void * pages = m->hksAllocator(m->hksAllocatorUserdata, 0, 0, size);
        if (pages) {
            m->hks_size += size;
            return pages;
        }
    }
    return MFAIL;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

// The value of a test goes to the register, or nowhere: then a plain test is enough.
int CodeGenerator::patchTestsetToRegister(unsigned int pc, unsigned int target) {
    unsigned int * instruction = getJumpControlInstruction(pc);
    if (GET_OPCODE(*instruction) != HKS_OPCODE_TESTSET)
        return 0;
    if (target != 255 && target != GET_OPERAND_B(*instruction))
        *instruction = SET_INSN_ARGA(*instruction, target);
    else
        *instruction = BUILD_INSN_ABC(HKS_OPCODE_TEST, GET_OPERAND_B(*instruction), 0, GET_OPERAND_C(*instruction));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace dlmalloc {

int hks_unmap(malloc_state *apMalloc_state, void *apBuffer, unsigned __int64 aiValue) {
    apMalloc_state->hksAllocator(apMalloc_state->hksAllocatorUserdata, apBuffer, aiValue, 0);
    apMalloc_state->hks_size -= aiValue;
    return 0;
}

}}}  // namespace hkbInternal::hks::dlmalloc

namespace hkbInternal { namespace hks {

void CodeGenerator::removeTestValues(int list) {
    for (; list != -1; list = getJumpTarget(list))
        patchTestsetToRegister(list, 255);
}

int CodeGenerator::hasJumps(const CodeGenerator::ExpDescription &arExpDescription) const {
    return arExpDescription.m_trueExitsJumpList != arExpDescription.m_falseExitsJumpList ? 1 : 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

static size_t hks_defaultOutOfMemory(void *, size_t) { return 0; }

static void hks_defaultLowWarn(void *, size_t, size_t) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

// Whether a jump of the list does not bring its value along.
int CodeGenerator::checkNeedsValue(int list) {
    for (; list != -1; list = getJumpTarget(list)) {
        const unsigned int instruction = *getJumpControlInstruction(list);
        if (GET_OPCODE(instruction) != HKS_OPCODE_TESTSET)
            return 1;
    }
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

HksFixedHeapSettings::HksFixedHeapSettings()
    : m_size(0x200000), m_allocator(hks_defaultAllocator), m_userdata(0), m_outofmemory(hks_defaultOutOfMemory), m_lowMemoryWarningPercent(100), m_lowMemoryWarn(hks_defaultLowWarn) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

unsigned int CodeGenerator::emitLabelledLoadbool(unsigned int auiValue, int aiValue, int aiValue2) {
    emitCurrentLabel();
    return appendCodeABC(HKS_OPCODE_LOADBOOL, auiValue, aiValue != 0, aiValue2);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void * hks_fixedheapcreate(HksFixedHeapSettings &settings) {
    void * base = settings.m_allocator(settings.m_userdata, 0, 0, settings.m_size);
    hks::dlmalloc::malloc_state * heap = static_cast<hks::dlmalloc::malloc_state *>(hks::dlmalloc::hks_create_mspace_with_base(base, settings.m_size, 0));
    heap->hksAllocator = settings.m_allocator;
    heap->hksAllocatorUserdata = settings.m_userdata;
    heap->hksBase = base;
    heap->hksOutOfMemory = settings.m_outofmemory;
    heap->hksLowMemoryWarningPercent = settings.m_lowMemoryWarningPercent;
    heap->hksLowMemoryWarn = settings.m_lowMemoryWarn;
    return heap;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::patchJumpsToHere(int aiValue) {
    emitCurrentLabel();
    concatJumpLists(getTopFun().m_listJpc, aiValue);
}

void CodeGenerator::patchJumpListAux(int list, int valueTarget, unsigned int target, int defaultTarget) {
    while (list != -1) {
        const int next = getJumpTarget(list);
        if (patchTestsetToRegister(list, target))
            setJumpTarget(list, valueTarget);
        else
            setJumpTarget(list, defaultTarget);
        list = next;
    }
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_fixedheapdestroy(void *space) {
    hks::dlmalloc::malloc_state * heap = static_cast<hks::dlmalloc::malloc_state *>(space);
    lua_Alloc allocator = heap->hksAllocator;
    void * userdata = heap->hksAllocatorUserdata;
    void * base = heap->hksBase;
    size_t size = heap->hks_size;
    hks::dlmalloc::hks_destroy_mspace(space);
    allocator(userdata, base, size, 0);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::dischargeCurrentJumps() {
    patchJumpListAux(getTopFun().m_listJpc, getTopFun().m_instructions.getSize(), 255, getTopFun().m_instructions.getSize());
    getTopFun().m_listJpc = -1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void * hks_fixedheapallocator(void *space, void *block, size_t oldSize, size_t newSize) {
    hks::dlmalloc::malloc_state * heap = static_cast<hks::dlmalloc::malloc_state *>(space);
    if (newSize == 0) {
        hks::dlmalloc::hks_mspace_free(space, block);
        heap->hksCurrentSize -= oldSize;
        return 0;
    }
    void * result = hks::dlmalloc::hks_mspace_realloc(space, block, newSize);
    if (result) {
        heap->hksCurrentSize += newSize - oldSize;
        if (heap->hksCurrentSize > heap->hks_size * heap->hksLowMemoryWarningPercent / 100)
            heap->hksLowMemoryWarn(space, heap->hksCurrentSize, heap->hks_size);
    }
    return result;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::patchJumpList(int aiValue, int aiValue2) {
    if (aiValue2 == getTopFun().m_instructions.getSize())
        patchJumpsToHere(aiValue);
    else
        patchJumpListAux(aiValue, aiValue2, 255, aiValue2);
}

void CodeGenerator::emitGoIfTrue(ExpDescription &expression) {
    transformToRegister(expression);
    int exit;
    switch (expression.m_kind) {
    case VTRUE:
    case VK:
    case VKNUM:
        exit = -1;
        break;
    case VFALSE:
        exit = appendCodeJump();
        break;
    case VJMP:
        invertJump(expression);
        exit = expression.getInfo();
        break;
    default:
        exit = emitJumpOnCondition(expression, 0);
        break;
    }
    concatJumpLists(expression.m_falseExitsJumpList, exit);
    patchJumpsToHere(expression.m_trueExitsJumpList);
    expression.m_trueExitsJumpList = -1;
}

void CodeGenerator::emitGoIfFalse(ExpDescription &expression) {
    transformToRegister(expression);
    int exit;
    switch (expression.m_kind) {
    case VNIL:
    case VFALSE:
        exit = -1;
        break;
    case VTRUE:
        exit = appendCodeJump();
        break;
    case VJMP:
        exit = expression.getInfo();
        break;
    default:
        exit = emitJumpOnCondition(expression, 1);
        break;
    }
    concatJumpLists(expression.m_trueExitsJumpList, exit);
    patchJumpsToHere(expression.m_falseExitsJumpList);
    expression.m_falseExitsJumpList = -1;
}

int CodeGenerator::emitJumpOnCondition(ExpDescription &expression, int condition) {
    if (expression.m_kind == VRELOCABLE) {
        const unsigned int instruction = getTopFunInst(expression.getInfo());
        if (GET_OPCODE(instruction) == HKS_OPCODE_NOT) {
            getTopFun().m_instructions.decrement();
            getTopFun().m_debugLineNumbers.decrement();
            return emitBooleanJmp(HKS_OPCODE_TEST, GET_OPERAND_B(instruction), 0, !condition);
        }
    }
    transformToAnyRegister(expression);
    freeExpressionTemporary(expression);
    return emitBooleanJmp(HKS_OPCODE_TESTSET, 255, expression.getInfo(), condition);
}

int CodeGenerator::int2fb(unsigned int auiValue) const {
    unsigned int uiValue = 0;
    unsigned int uiValue2 = auiValue;
    if (auiValue >= 16) {
        unsigned int uiValue3 = 0;
        unsigned int uiValue4 = auiValue;
        do {
            uiValue4 = uiValue4 + 1 >> 1;
            ++uiValue3;
        } while (uiValue4 >= 16);
        uiValue = uiValue3;
        uiValue2 = uiValue4;
    }
    if (uiValue2 < 8)
        return uiValue2;
    return uiValue * 8 + 8 | uiValue2 - 8;
}

void CodeGenerator::signalError(const char *apString) {
    m_stateInterface->signalError(apString);
}

void CodeGenerator::signalError(const char *format, InternString *name) {
    char message[1024];
    hkss_stringPrint(message, sizeof(message), format, name->getData());
    signalError(message);
}

void CodeGenerator::signalError(const char *format, const char *name) {
    char message[1024];
    hkss_stringPrint(message, sizeof(message), format, name);
    signalError(message);
}

void CodeGenerator::signalError(const char *format, InternString *name1, InternString *name2) {
    char message[1024];
    hkss_stringPrint(message, sizeof(message), format, name1->getData(), name2->getData());
    signalError(message);
}

void CodeGenerator::signalError(const char *format, InternString *name1, InternString *name2, InternString *name3) {
    char message[1024];
    hkss_stringPrint(message, sizeof(message), format, name1->getData(), name2->getData(), name3->getData());
    signalError(message);
}

void CodeGenerator::signalError(const char *format, InternString *name, HksObjectType type) {
    char message[1024];
    hkss_stringPrint(message, sizeof(message), format, name->getData(), s_compilerTypeName[type + 2]);
    signalError(message);
}

}}  // namespace hkbInternal::hks
