#pragma once
#include "havok/havokenums.h"
#include "havok/script/vm/lauxlib.h"
#include "havok/script/vm/lua.h"
#include "havok/script/vm/virtualmachine/hksextendedapi.h"
#include "havok/script/vm/virtualmachine/metamethod.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

// What the source files of the virtual machine use of each other. hksi_X is what the machine itself calls for X.

namespace hkbInternal {

// What a function of C returns when it has yielded. Otherwise it is the number of results.
const int HKS_YIELD = -234325;

class HksFixedHeapSettings;
struct hksInstruction;

namespace hks {

class Metatable;
struct HashTable;
struct HksClosure;
struct HksGcWeights;
struct Method;
struct RegexCapture;
struct rg_state;
struct StructInst;
struct StructProto;

}  // namespace hks

using namespace hks;

// hks_dlmalloc.cpp
void * hks_fixedheapcreate(HksFixedHeapSettings &);
void hks_fixedheapdestroy(void *);
void * hks_fixedheapallocator(void *, void *, unsigned __int64, unsigned __int64);

// memory.cpp
void * hksAlloc(unsigned __int64, unsigned __int64);
void hksFree(void *);
void * hks_defaultAllocator(void *, void *, unsigned __int64, unsigned __int64);

// hksstring.cpp
int hkss_stringPrintVector(char *, unsigned __int64, const char *, char *);
int hkss_stringPrint(char *, unsigned __int64, const char *, ...);

// bytecodecompatibility.cpp
namespace hks {
void pushCompatibilityErrorString(lua_State *, char);
}

// bytecodereader.cpp
namespace hks {
hksInstruction * getNextInstruction(lua_State *, const Method *, hksInstruction *, int &, unsigned __int64);
}

// bytecodewriter.cpp
namespace hks {
const hksInstruction * getNextInstruction(const Method *, const hksInstruction *, unsigned __int64);
}

// compilerinterface.cpp
namespace hks {
int Compiler(lua_State *, const HksCompilerSettings &, lua_Reader, void *, const char *);
}

// hooks.cpp
namespace hks {
void debug_checkLineAndCountImpl(lua_State *, const HksClosure *, const hksInstruction *);
void debug_hook_call(lua_State *, int, const hksInstruction *, int);
}

// vm-debug.cpp
int hksi_hks_debugprint(lua_State *, int);
int hks_debugprint(lua_State *, int);
lua_Hook hksi_lua_gethook(lua_State *);
int hksi_lua_gethookcount(lua_State *);
int hksi_lua_gethookmask(lua_State *);
int hksi_lua_sethook(lua_State *, lua_Hook, int, int);
int hksi_lua_getinfo(lua_State *, const char *, lua_Debug *);
const char * hksi_lua_getlocal(lua_State *, lua_Debug *, int);
int hksi_lua_getstack(lua_State *, int, lua_Debug *);
const char * hksi_lua_getupvalue(lua_State *, int, int);
const char * hksi_lua_setlocal(lua_State *, lua_Debug *, int);
const char * hksi_lua_setupvalue(lua_State *, int, int);
void hksi_hks_profile(lua_State *, int);
void hks_profile(lua_State *, int);
void hksi_hks_tick(lua_State *);
void hks_tick(lua_State *);
void hksi_hks_setfname(lua_State *, const char *);
void hks_setfname(lua_State *, const char *);

// vm-debug.cpp
namespace hks {
void fillInShortSource(char *, unsigned __int64, const char *);
}

// hksobject.cpp
void hks_obj_assertCanUseForReffing(lua_State *, const HksObject *);
int hks_obj_markUsedForReffing(lua_State *, const HksObject *);

// hksobject_struct.cpp
void hks_obj_rawgetslot_outofline(lua_State *, const StructInst *, InternString *);
void hks_obj_rawsetslot_assignment(lua_State *, StructInst *, const HksObject *, unsigned int, const char *, unsigned int);
void hks_obj_rawsetslot_assignment_nogc(lua_State *, StructInst *, const HksObject *, unsigned int, const char *, unsigned int);
void hks_obj_rawsetslot_outofline(lua_State *, StructInst *, InternString *);

// interpreter.cpp
namespace hks {
int toboolean_reg(HksObject);
}

// upvalue.cpp
namespace hks {
void closePendingUpvalues(lua_State *, HksObject *);
}

// table.cpp
namespace hks {
unsigned int HASH_HKS_OBJECT(unsigned int, const HksObject *);
}

// lib-coroutine.cpp
namespace hks {
const char * threadGetStatus(lua_State *, lua_State *);
}

// lib-string-regex.cpp
namespace hks {
void regexCheckPredefinedSets();
rg_state * parse_pattern(lua_State *, const char *, unsigned __int64, int, char *);
int rg_find(rg_state *, const char *, unsigned __int64, const unsigned __int64, unsigned __int64 *, unsigned __int64 *, RegexCapture *);
}

// luastatedebuginstance.cpp
namespace hks {
void runSideEffects(lua_State *, lua_Debug *, int, int, int);
void createEnvironment(lua_State *, lua_Debug *);
}

// hksstruct.cpp
namespace hks {
namespace StructUtil {
const StructProto * findProto(lua_State *, InternString *);
const StructProto * findProtoSafe(lua_State *, unsigned int);
int canAddAnotherProto(lua_State *);
const StructProto * newStructProto(lua_State *, const StructProto *);
StructInst * newInstance(lua_State *, const StructProto *);
StructInst * newInstance(lua_State *, const StructProto *, unsigned int, unsigned int);
HksObjectType resolveType(InternString *);
void throwTypeError(lua_State *, HksObjectType, const StructProto *, const HksObject *, const char *, ...);
}
}

// memoryutils.cpp
namespace hks {
int OutOfMemoryError(lua_State *, unsigned __int64);
void getTableMemory(lua_State *, unsigned __int64, unsigned __int64, unsigned __int64, void **);
}

// metatable.cpp
namespace hks {
HksObject HKS_METATABLE_GET(const lua_State *, Metatable *, Metamethod);
HksObject HKS_METATABLE_GET(const lua_State *, HashTable *, Metamethod);
HksObject HKS_METATABLE_GET(const lua_State *, StructInst *, Metamethod);
HksObject * non_function_call(lua_State *, HksObject *, HksObject *);
void callBinaryHandler(lua_State *, const HksObject *, const HksObject *, Metamethod, const char *, const hksInstruction *);
HksObject getrelhandler(lua_State *, const HksObject *, const HksObject *, Metamethod, const char *);
HksObject getcomphandler(lua_State *, const HksObject *, const HksObject *, Metamethod);
void setMetaTable(lua_State *, const HksObject *, const HksObject *);
HksObject call_meta_two(lua_State *, HksObject, const HksObject *, const HksObject *);
HksObject gettable_event_outofline_table(lua_State *, HksObject, const HksObject *, const hksInstruction *, unsigned int);
HksObject gettable_event_outofline_struct(lua_State *, HksObject, const HksObject *, const hksInstruction *, unsigned int);
HksObject gettable_event_outofline_other(lua_State *, HksObject, const HksObject *, const hksInstruction *, unsigned int);
HksObject gettable_event_outofline_tail(lua_State *, HksObject, const HksObject *, const hksInstruction *, HksObject, unsigned int);
HksObject gettable_event_string_outofline_table(lua_State *, HksObject, HksObject, const hksInstruction *, unsigned int);
HksObject gettable_event_string_outofline_struct(lua_State *, HksObject, HksObject, const hksInstruction *, unsigned int);
HksObject gettable_event_string_outofline_other(lua_State *, HksObject, HksObject, const hksInstruction *, unsigned int);
HksObject gettable_event_string_outofline_tail(lua_State *, HksObject, HksObject, const hksInstruction *, HksObject, unsigned int);
HksObject gettable_event_number_outofline_table(lua_State *, HksObject, float, const hksInstruction *, unsigned int);
HksObject gettable_event_number_outofline_struct(lua_State *, HksObject, float, const hksInstruction *, unsigned int);
HksObject gettable_event_number_outofline_other(lua_State *, HksObject, float, const hksInstruction *, unsigned int);
HksObject gettable_event_number_outofline_tail(lua_State *, HksObject, float, const hksInstruction *, HksObject, unsigned int);
void settable_event_outofline(lua_State *, HksObject, const HksObject *, const HksObject *, const hksInstruction *, unsigned int);
void settable_event_outofline_string(lua_State *, HksObject, InternString *, const HksObject *, const hksInstruction *, unsigned int);
void settable_event_outofline_number(lua_State *, HksObject, float, const HksObject *, const hksInstruction *, unsigned int);
}

// bytecodeoptimizer.cpp
namespace hks {
void specialize_instruction_sequence(lua_State *, HksObject *, unsigned int *, int);
}

// serializer.cpp
void hks_persist(lua_State *, lua_Writer, void *);
void hks_unpersist(lua_State *, lua_Reader, void *);

// utils.cpp
namespace hks {
int stringToNumber(const char *, unsigned __int64, float &);
int compareString(InternString *, InternString *);
HksClosure * createHksClosure(lua_State *, Method *, HashTable *);
}

// vm-aux.cpp
void hksi_luaL_addchar(luaL_Buffer *, char);
void hksi_luaL_addlstring(luaL_Buffer *, const char *, unsigned __int64);
void hksi_luaL_addstring(luaL_Buffer *, const char *);
void hksi_luaL_addvalue(luaL_Buffer *);
int hksi_luaL_error(lua_State *, const char *, ...);
int hksi_luaL_argerror(lua_State *, int, const char *);
void hksi_luaL_buffinit(lua_State *, luaL_Buffer *);
void hksi_luaL_pushresult(luaL_Buffer *);
const char * hksi_luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_luaL_checkstack(lua_State *, int, const char *);
void hksi_luaL_checktype(lua_State *, int, int);
void hksi_hksL_checktable(lua_State *, int);
void hksL_checktable(lua_State *, int);
int hksi_luaL_getmetafield(lua_State *, int, const char *);
int hksL_loadfile(lua_State *, const HksCompilerSettings &, const char *);
int hksL_loadnamedstring(lua_State *, const HksCompilerSettings &, const char *, unsigned __int64, const char *);
int hksi_hksL_loadbuffer(lua_State *, const HksCompilerSettings &, const char *, unsigned __int64, const char *);
int hksL_loadbuffer(lua_State *, const HksCompilerSettings &, const char *, unsigned __int64, const char *);
int hksi_luaL_loadbuffer(lua_State *, const char *, unsigned __int64, const char *);
const char * hksi_luaL_optlstring(lua_State *, int, const char *, unsigned __int64 *);
char * hksi_luaL_prepbuffer(luaL_Buffer *);
int stateGetStackPosition(lua_State *, int);
int hksi_luaL_ref(lua_State *, int);
void hksi_luaL_unref(lua_State *, int, int);
void hksL_register(lua_State *, const char *, const luaL_Reg *, int);
const char * hksi_luaL_typename(lua_State *, int);
int hksi_luaL_typerror(lua_State *, int, const char *);
void hksi_luaL_where(lua_State *, int);
void hksi_hks_traceback(lua_State *, lua_State *, int, int);
void hks_traceback(lua_State *, lua_State *, int, int);
int hksi_hksL_loadstring(lua_State *, const HksCompilerSettings &, const char *);
int hksL_loadstring(lua_State *, const HksCompilerSettings &, const char *);
int hksi_luaL_loadstring(lua_State *, const char *);
void hksL_tostring(lua_State *, int);
void hksL_totable(lua_State *);
void hksi_hksL_checkstruct(lua_State *, int, const char *, int);
void hksL_checkstruct(lua_State *, int, const char *, int);

// vm-aux.cpp
namespace hks {
void hksi_prepareLError(lua_State *, const char *, const char *, char *);
void prepareLError(lua_State *, const char *, const char *, char *);
}

// vm-core.cpp
int vm_intern_inext(lua_State *);
int vm_intern_next(lua_State *);
int hks_next_placeholder(lua_State *);
void hksi_hks_setname(lua_State *, const char *);
void hks_setname(lua_State *, const char *);
const char * hksi_hks_getname(lua_State *);
const char * hks_getname(lua_State *);
lua_State * hksi_hks_newstate(const HksStateSettings &);
lua_State * hks_newstate(const HksStateSettings &);
lua_State * hksi_lua_newthread(lua_State *);
lua_CFunction hksi_lua_atpanic(lua_State *, lua_CFunction);
void hksi_hks_dumpstats(lua_State *);
void hks_dumpstats(lua_State *);
void hksi_lua_close(lua_State *);
void hksi_lua_call(lua_State *, int, int);
int hksi_lua_pcall(lua_State *, int, int, int);
int hksi_lua_cpcall(lua_State *, lua_CFunction, void *);
int hksi_lua_gc(lua_State *, int, int);
int hksi_hks_dump(lua_State *, lua_Writer, void *, HksBytecodeStrippingLevel);
int hks_dump(lua_State *, lua_Writer, void *, HksBytecodeStrippingLevel);
int hksi_lua_dump(lua_State *, lua_Writer, void *);
int hksi_hks_load(lua_State *, const HksCompilerSettings &, lua_Reader, void *, const char *);
int hks_load(lua_State *, const HksCompilerSettings &, lua_Reader, void *, const char *);
int hksi_lua_load(lua_State *, lua_Reader, void *, const char *);
void hksi_hks_pushnamedcclosure(lua_State *, lua_CFunction, int, const char *, int);
void hks_pushnamedcclosure(lua_State *, lua_CFunction, int, const char *, int);
void hksi_hks_pushcclosure(lua_State *, lua_CFunction, int, const char *, int, int);
void hks_pushcclosure(lua_State *, lua_CFunction, int, const char *, int, int);
const char * hksi_lua_pushfstring(lua_State *, const char *, ...);
const char * hksi_lua_pushvfstring(lua_State *, const char *, char *);
const char * hksi_lua_typename(lua_State *, int);
void hksi_lua_concat(lua_State *, int);
void hksi_lua_createtable(lua_State *, int, int);
int hksi_hks_error(lua_State *, HksError);
int hks_error(lua_State *, HksError);
lua_Alloc hksi_lua_getallocf(lua_State *, void **);
void * hksi_lua_newuserdata(lua_State *, unsigned __int64);
int hksi_lua_resume(lua_State *, int);
int hksi_lua_yield(lua_State *, int);
void hksi_lua_setallocf(lua_State *, lua_Alloc, void *);
void hksi_hks_graphheap(lua_State *, const char *);
void hks_graphheap(lua_State *, const char *);
void hksi_hks_memorystats(lua_State *, const char *);
void hks_memorystats(lua_State *, const char *);
int hksi_hks_debugbreakpoint(lua_State *, const char *);
int hks_debugbreakpoint(lua_State *, const char *);
void hksi_hks_setgcweights(lua_State *, const HksGcWeights &);
void hks_setgcweights(lua_State *, const HksGcWeights &);
const HksGcWeights & hksi_hks_getgcweights(lua_State *);
const HksGcWeights & hks_getgcweights(lua_State *);
void hksi_hks_combine(lua_State *, int, const char *);
void hks_combine(lua_State *, int, const char *);

// vm-core.cpp
namespace hks {
HashTable * GetCurrentCallingEvironment(lua_State *);
void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
void vm_resume(lua_State *, void *, int, const hksInstruction *);
int runProtectedAndFixStack(lua_State *, void (*)(lua_State *, void *, int, const hksInstruction *), void *, int);
}

// vm-core_struct.cpp
const char * hksi_hks_structname(lua_State *, int);
const char * hks_structname(lua_State *, int);
void hksi_hks_newstruct(lua_State *, const char *, int);
void hks_newstruct(lua_State *, const char *, int);
int hksi_hks_structid(lua_State *, int);
int hks_structid(lua_State *, int);
void hksi_hks_createstruct(lua_State *, const StructProto *);

// interpreter.cpp
namespace hks {
template <int SHARING_MODE> int execute(lua_State *, const hksInstruction *, int);
}

}  // namespace hkbInternal
