#include <ctype.h>
#include <direct.h>
#include <locale.h>
#include <math.h>
#include <share.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include "havok/behavior/behavior/generator/script/lua/hkbluabase.h"
#include "havok/havokenums.h"
#include "havok/script/vm/debugger/breakpoint.h"
#include "havok/script/vm/debugger/debugger.h"
#include "havok/script/vm/debugger/debuginstance.h"
#include "havok/script/vm/debugger/nettransport.h"
#include "havok/script/vm/debugger/nettransporttcpip.h"
#include "havok/script/vm/lauxlib.h"
#include "havok/script/vm/luaplus/luafunction.h"
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luapluscd.h"
#include "havok/script/vm/luaplus/luastate.h"
#include "havok/script/vm/luaplus/luastateoutfile.h"
#include "havok/script/vm/luaplus/luatableiterator.h"
#include "havok/script/vm/platform/file/filewindows.local.h"
#include "havok/script/vm/platform/memory/hks_dlmalloc.local.h"
#include "havok/script/vm/virtualmachine/apistackcheck.h"
#include "havok/script/vm/virtualmachine/compiler/bytecodereader.h"
#include "havok/script/vm/virtualmachine/compiler/bytecodewriter.h"
#include "havok/script/vm/virtualmachine/compiler/compilerlexer.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparseacceptor.h"
#include "havok/script/vm/virtualmachine/compiler/compilerparser.h"
#include "havok/script/vm/virtualmachine/compiler/compilerreader.h"
#include "havok/script/vm/virtualmachine/compiler/compilersdcodegenerator.h"
#include "havok/script/vm/virtualmachine/compiler/compilerstateinterface.h"
#include "havok/script/vm/virtualmachine/compiler/hksbuffer.h"
#include "havok/script/vm/virtualmachine/compiler/preprocessor.h"
#include "havok/script/vm/virtualmachine/hksextendedapi.h"
#include "havok/script/vm/virtualmachine/hksstruct.h"
#include "havok/script/vm/virtualmachine/kernel/callstack.h"
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/kernel/interpreter.local.h"
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/kernel/upvalue.h"
#include "havok/script/vm/virtualmachine/kstable/table.h"
#include "havok/script/vm/virtualmachine/lib/lib-base.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-io.h"
#include "havok/script/vm/virtualmachine/lib/lib-io.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-serialize.h"
#include "havok/script/vm/virtualmachine/lib/lib-serialize.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-string-regex.local.h"
#include "havok/script/vm/virtualmachine/lua_impl.inl"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollectorweights.h"
#include "havok/script/vm/virtualmachine/memory/memorymanager.h"
#include "havok/script/vm/virtualmachine/memoryutils.h"
#include "havok/script/vm/virtualmachine/memoryutils.local.h"
#include "havok/script/vm/virtualmachine/profile/instructionprofiler.local.h"
#include "havok/script/vm/virtualmachine/serialization/serializer.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/string/internstring.h"
#include "havok/script/vm/virtualmachine/visitors/heapassertions.h"
#include "havok/script/vm/virtualmachine/visitors/heapvisitor.h"
#include "havok/script/vm/virtualmachine/visitors/heapvisualizer.h"
#include "havok/script/vm/virtualmachine/vm-functions.local.h"
#include "havok/script/vm/virtualmachine/vm-types.h"

namespace hkbInternal { const char *hksi_luaL_typename(lua_State *, int); }
namespace hkbInternal { int hksi_hksL_loadstring(lua_State *, const HksCompilerSettings &, const char *); }
namespace hkbInternal { namespace LuaPlus { extern void (*g_errorFunction)(lua_State *, const char *); } }
namespace hkbInternal { void lua_close(lua_State *); }
namespace hkbInternal { int hks_obj_setmetatable(lua_State *, const HksObject *, const HksObject *); }
namespace hkbInternal { namespace hks { int Compiler(lua_State *, const HksCompilerSettings &, const char *(*)(lua_State *, void *, unsigned __int64 *), void *, const char *); } }
namespace hkbInternal { namespace hks { namespace StructUtil { StructInst *newInstance(lua_State *, const StructProto *); } } }
namespace hkbInternal { namespace hks { void setMetaTable(lua_State *, const HksObject *, const HksObject *); } }
namespace hkbInternal { namespace hks { int table_concat(lua_State * state); } }
namespace hkbInternal { namespace hks { int table_maxn(lua_State * state); } }
extern const hkbInternal::luaL_Reg struct_functions[6];
namespace hkbInternal { void hksL_register(lua_State *, const char *, const luaL_Reg *, int); }
namespace hkbInternal { namespace hks { int os_setlocale(lua_State * state); } }
namespace hkbInternal { namespace hks { int os_time(lua_State * state); } }
extern const hkbInternal::luaL_Reg debug_functions[16];
extern const hkbInternal::luaL_Reg profile_functions[10];
extern const hkbInternal::luaL_Reg hks_functions[4];
extern const hkbInternal::luaL_Reg serialize_functions[3];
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
namespace hkbInternal { const char *luaL_checklstring(lua_State *, int, unsigned __int64 *); }
namespace hkbInternal { namespace hks { const char * base_load_reader(lua_State * state, void * data, unsigned __int64 * size); } }
namespace hkbInternal { namespace hks { int base_getmetatable(lua_State * state); } }
namespace hkbInternal { namespace hks { int base_hpairs(lua_State * state); } }
namespace hkbInternal { namespace hks { int base_rawequal(lua_State * state); } }
namespace hkbInternal { namespace hks { int coroutine_resume_helper(lua_State * state, lua_State * coroutine, int numArgs); } }
namespace hkbInternal { namespace hks { int io_read_file(lua_State * state); } }
namespace hkbInternal { namespace hks { int io_readline(lua_State * state, HksFile * file); } }
namespace hkbInternal { namespace hks { int io_input_or_output(lua_State * state, int index, const char * mode); } }
namespace hkbInternal { namespace hks { int io_type(lua_State * state); } }
namespace hkbInternal { namespace hks { int lessthan(lua_State * state, int a, int b, int noFunction); } }

namespace hkbInternal {

void hksf_debugprintf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    hksf_debugvprintf(format, args);
    va_end(args);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

HeapAssertions::HeapAssertions(lua_State *apLua_State) : state(apLua_State) {
    run();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void *hksAlloc(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return _aligned_malloc(aiValue, aiValue2);
}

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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaState *LuaState::Create(bool abValue) {
    HksStateSettings kHksStateSettings;
    return Create(kHksStateSettings, abValue);
}

}}  // namespace hkbInternal::LuaPlus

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

IProfiler::IProfiler(const char *apString) : m_opcodeName(apString) {}

int netTransportTCPIP::isInvalidSocket(unsigned __int64 aiValue) {
    return aiValue == 0xFFFFFFFFFFFFFFFF ? 1 : 0;
}

IProfiler::~IProfiler() {}

ApiStackCheck::~ApiStackCheck() {}

HksCharacterBuffer::~HksCharacterBuffer() {
    m_state->m_global->m_memory.release(m_buffer, m_bufferSize, Alloc_CharacterBuffer);
    m_bufferSize = 0;
    m_buffer = 0;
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

CompilerReader::~CompilerReader() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaStateOutFile::LuaStateOutFile() : m_file(0), m_fileOwner(false) {}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

MemoryBuffer::~MemoryBuffer() {
    m_state->m_global->m_memory.release(m_data, m_size, Alloc_Serialize_MemBuffer);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

static void hks_default_luaplus_errorFunc(lua_State *, const char *message) {
    fprintf(stderr, "LuaFunction Error: %s\n", message);
    __debugbreak();
}

void (*g_errorFunction)(lua_State *, const char *) = hks_default_luaplus_errorFunc;

}}  // namespace hkbInternal::LuaPlus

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

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaStateOutFile::LuaStateOutFile(lua_State *apLua_State, const char *apString) : m_file(0), m_fileOwner(false) {
    LuaStateOutFile::Open(apLua_State, apString);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void HeapVisualizer::print_object_start(void *apBuffer, const char *apString) {
    write("\t<object address=\"%p\" type=\"%s\" >\n", apBuffer, apString);
}

DebugInstance::DebugInstance(Debugger *apDebugger, lua_State *apLua_State) : m_savedObjects(-2), m_activeState(0),
                             m_mainState(apLua_State), m_owner(apDebugger), m_DebuggerLevel(0), stored_Hook_level(-2), m_clearHook(false),
                             stored_Hook_return_addr(0), m_debugStepLastLine(-1), runtimeProfileSendBufferWritePosition(0) {
    hksi_lua_createtable(apLua_State, 0, 1);
    m_keepAliveObjects = hksi_luaL_ref(apLua_State, -10000);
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

netTransport::~netTransport() {
    if (m_recvBuffer)
        m_parent->Allocate(m_recvBuffer, m_recvBufferSize, 0);
}

void HeapVisualizer::print_field_link(int aiValue, void *apBuffer, bool abValue) {
    write("\t\t<link field=\"%d\" destination=\"%p\" weak=\"%s\" />\n", aiValue, apBuffer, abValue ? "true" : "false");
}

static int math_abs(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, fabsf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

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

InternString *InternString::getStringMemory(lua_State *apLua_State, unsigned __int64 aiValue) {
    return static_cast<InternString *>(getMemoryNoSweep(apLua_State, aiValue + 27, Alloc_String));
}

Parser::~Parser() {}

BytecodeReader::Reader::Reader(lua_State *apLua_State, const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer,
                               const char *apString, unsigned __int64 aiValue) : m_owner(0), m_state(apLua_State), m_reader(apValue),
                               m_readerData(apBuffer), m_bytesRemaining(aiValue), m_bufferPos(apString), m_streamState(STREAM_OK),
                               m_sizeTSize(0), m_stringbuffer(0), m_stringbuffersize(0), m_offset(0) {}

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

void HeapVisualizer::print_link(void *apBuffer, const char *apString) {
    write("\t\t<link destination=\"%p\" label=\"%s\" />\n", apBuffer, apString);
}

int os_execute(lua_State *state) {
    const char * command = luaL_optlstring(state, 1, 0, 0);
    hksi_lua_pushinteger(state, system(command));
    return 1;
}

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

namespace hkbInternal { namespace hks {

void CodeGenerator::onDefstructBacktable() {
    if (m_settings.isEmitStruct() != 0) {
        if (m_structProto.hasBacking() == 0)
            m_structProto.enableBacking();
        else
            signalError("Duplicate 'proxytable' slot definition.");
    }
}

StringReader::StringReader(lua_State *apLua_State) : m_state(apLua_State) {
    const char *pLuaL_checklstring = luaL_checklstring(apLua_State, -1, &m_dataSize);
    m_size = m_dataSize;
    void *pMemoryNoHeader = getMemoryNoHeader(m_state, m_dataSize, Alloc_Serialize_StringReader);
    m_data = static_cast<char *>(pMemoryNoHeader);
    memcpy(pMemoryNoHeader, pLuaL_checklstring, m_size);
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

netTransport::netTransport(Debugger *apDebugger) : m_parent(apDebugger), m_status(NOT_SETUP), m_recvBuffer(0), m_recvBufferSize(0) {}

unsigned __int64 FrequencyProfiler::opcodeFrequency() const {
    return m_freq;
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

static int math_asin(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, asinf(x));
    return 1;
}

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

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static void createFileHandle(lua_State *state, HksFile *file, int type) {
    io_file_handle * handle = static_cast<io_file_handle *>(lua_newuserdata(state, sizeof(io_file_handle)));
    handle->f = file;
    handle->type = type;
    luaL_getmetatable(state, "FILE*");
    hksi_lua_setmetatable(state, -2);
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

static int math_atan(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, atanf(x));
    return 1;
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

StringReader::~StringReader() {
    m_state->m_global->m_memory.release(m_data, m_dataSize, Alloc_Serialize_StringReader);
}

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

static int math_atan2(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    float y = luaL_checknumber(state, 2);
    hksi_lua_pushnumber(state, atan2f(x, y));
    return 1;
}

unsigned __int64 HksCharacterBuffer::getDataLen() const {
    return m_dataLen;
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

namespace hkbInternal {

int hksi_lua_gethookcount(lua_State *apLua_State) {
    return apLua_State->m_debugHook.m_count;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void HksCharacterBuffer::setDataLen(unsigned __int64 aiValue) {
    m_dataLen = aiValue;
}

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

static int math_ceil(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, ceilf(x));
    return 1;
}

void Parser::checkCurrentToken(int aiValue) {
    if (m_lexer->getCurrentToken().getId() != aiValue)
        signalTokenExpectedError(aiValue);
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

unsigned int SimpleCompilerState::getLastLine() {
    return m_lexer->getLastLineNumber();
}

void GarbageCollector::decrementCounter(int aiValue) {
    m_stepsLeft -= aiValue;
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

void MemoryManager::releaseAllMethods() {}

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

static int os_sleep(lua_State *state) {
    int seconds = luaL_checkinteger(state, 1);
    Sleep(seconds * 1000);
    return 0;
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

void Debugger::RemoveAllBreakpoints() {
    m_breakpoints.DeleteAll();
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

char CompilerReader::peekNext() const {
    return *m_bufferPos;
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

GettableProfiler::NodeB::NodeB() {
    unsigned __int64 uiValue = 0;
    do {
        m_children[uiValue] = 0;
        m_mtFreq[uiValue] = 0;
        ++uiValue;
    } while (static_cast<__int64>(uiValue) < 14);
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

static int math_floor(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, floorf(x));
    return 1;
}

void Debugger::OnLoadNamedString(DebugInstance *apDebugInstance, const char *apString, unsigned __int64 aiValue, const char *apString2,
                                 char *apString3, unsigned __int64 aiValue2) {
    OnLoadNamedStringCallback(apDebugInstance, apString, aiValue, apString2, apString3, aiValue2);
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

namespace hkbInternal { namespace hks {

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

int luaopen_hks(lua_State *apLua_State) {
    hksL_register(apLua_State, "havokscript", &hks_functions[0], 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int coroutine_status(lua_State *state) {
    luaL_checktype(state, 1, LUA_TTHREAD);
    lua_State * coroutine = hksi_lua_tothread(state, 1);
    hksi_lua_pushstring(state, threadGetStatus(state, coroutine));
    return 1;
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

int StringTable::isEmptySlot(unsigned int auiValue) const {
    return !m_data[m_mask & auiValue];
}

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

}}  // namespace hkbInternal::hks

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

void StringTable::insert(InternString *apInternString, unsigned int auiValue) {
    unsigned int uiValue = auiValue;
    if (m_data[auiValue & m_mask]) {
        unsigned int uiValue2 = auiValue;
        do {
            ++uiValue2;
        } while (m_data[uiValue2 & m_mask]);
        uiValue = uiValue2;
    }
    m_data[uiValue & m_mask] = apInternString;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_mkdir(const char *name) {
    return _mkdir(name);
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

void * getMemoryNoSweepAllocator::allocate(MemoryManager &manager, unsigned __int64 size, AllocTypes type) {
    return manager.allocateNonSweptMemory(size, type);
}

void BytecodeReader::Reader::signalError(const char *apString) {
    m_owner->signalError(apString);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_addstring(luaL_Buffer *apLuaL_Buffer, const char *apString) {
    hksi_luaL_addstring(apLuaL_Buffer, apString);
}

int luaopen_struct(lua_State *apLua_State) {
    hksL_register(apLua_State, "struct", &struct_functions[0], 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int math_log10(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, log10f(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignInteger(LuaState *state, const int value) {
    ChangeState(state);
    hks_obj_newinteger(value, &m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hksi_hks_createstruct(lua_State *apLua_State, const hks::StructProto *apStructProto) {
    hks::StructInst *pNewInstance = hks::StructUtil::newInstance(apLua_State, apStructProto);
    HksObject *pTop = apLua_State->m_apistack.top;
    pTop->v.cClosure = reinterpret_cast<hks::cclosure *>(pNewInstance);
    pTop->t = 12;
    apLua_State->m_apistack.top = &pTop[1];
}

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

void * getMemoryNoHeaderAllocator::allocate(MemoryManager &manager, unsigned __int64 size, AllocTypes type) {
    return manager.allocateNoHeader(size, type);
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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignLightUserData(LuaState *apLuaState, void *apBuffer) {
    ChangeState(apLuaState);
    m_object.v.cClosure = static_cast<hks::cclosure *>(apBuffer);
    m_object.t = 2;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hks_next_placeholder(lua_State *apLua_State) {
    return 0;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

static int coroutine_wrap(lua_State *state) {
    coroutine_create(state);
    hks_pushcclosure(state, wrap_resume, 1, "wrap_resume", 1, 0);
    return 1;
}

InternString *StringTable::internHashed(lua_State *apLua_State, const char *apString, unsigned __int64 aiValue, unsigned int auiValue) {
    return real_intern_inplace(apLua_State, 0, apString, aiValue, auiValue);
}

int GarbageCollector::decrementNeedJump(int aiValue) {
    if (m_stepsLeft - aiValue < m_target)
        return 1;
    m_stepsLeft -= aiValue;
    return 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaopen_serialize(lua_State *apLua_State) {
    hksL_register(apLua_State, "serialize", &serialize_functions[0], 1);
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

void * getMemoryAllocator::allocate(MemoryManager &manager, unsigned __int64 size, AllocTypes type) {
    return manager.allocate(size, type);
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

static int coroutine_yield(lua_State *state) {
    return lua_yield(state, hksi_lua_gettop(state));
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

void Visitor::visit_children(WeakStack_Entry *apWeakStack_Entry) {
    visit_item(apWeakStack_Entry->m_table);
}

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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::AssignNil(LuaState *apLuaState) {
    ChangeState(apLuaState);
    m_object.t = 0;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

unsigned __int64 hksf_fwrite(const void *data, unsigned __int64 size, unsigned __int64 count, HksFile *file) {
    return fwrite(data, size, count, reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void StructProto::enableBacking() {
    m_hasBacking = 1;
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

int math_modf(lua_State *state) {
    float integral;
    float fraction = modff(luaL_checknumber(state, 1), &integral);
    hksi_lua_pushnumber(state, integral);
    hksi_lua_pushnumber(state, fraction);
    return 2;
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

float OpcodeAdd::go(float afValue, float afValue2) {
    return afValue + afValue2;
}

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

void CodeGenerator::onMkStructStart(InternString *apInternString) {
    if (m_settings.isEmitStruct() != 0) {
        const StructProto *pFindProto = StructUtil::findProto(m_state, apInternString);
        if (!pFindProto)
            signalError("Attempt to reference an undefined structure '%s'.", apInternString);
        m_mkStructProto = pFindProto;
    }
}

float OpcodeSub::go(float afValue, float afValue2) {
    return afValue - afValue2;
}

void CodeGenerator::onExpressionStart() {}

CompilerStateInterface *Preprocessor::setStateInterface(CompilerStateInterface *apCompilerStateInterface) {
    CompilerStateInterface *pStateInterface = m_stateInterface;
    m_stateInterface = apCompilerStateInterface;
    m_nextAcceptor->setStateInterface(apCompilerStateInterface);
    return pStateInterface;
}

float OpcodeMul::go(float afValue, float afValue2) {
    return afValue * afValue2;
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

float OpcodeDiv::go(float afValue, float afValue2) {
    return afValue / afValue2;
}

static int math_pow(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    float y = luaL_checknumber(state, 2);
    hksi_lua_pushnumber(state, powf(x, y));
    return 1;
}

int os_exit(lua_State *state) {
    exit(luaL_optinteger(state, 1, EXIT_FAILURE));
}

float OpcodePow::go(float afValue, float afValue2) {
    return powf(afValue, afValue2);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_argcheck(lua_State *apLua_State, int aiValue, int aiValue2, const char *apString) {
    if (aiValue == 0)
        luaL_argerror(apLua_State, aiValue2, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

float OpcodeUnm::go(float afValue, float afValue2) {
    return -afValue;
}

void CodeGenerator::onExpressionEnd() {}

HksClosure *CallStack::getLuaFunction(lua_State *apLua_State, int aiValue) const {
    return reinterpret_cast<HksClosure *>(getFunction(apLua_State, aiValue)->v.cClosure);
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

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onMkStructEnd() {}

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

void CodeGenerator::onUnaryOperatorEnd(unsigned int auiValue) {
    emitPrefixCode(auiValue);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_feof(HksFile *file) {
    return feof(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

void Breakpoint::Destroy(Debugger *apDebugger) {
    apDebugger->Allocate(this, 1072, 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksf_clearerr(HksFile *file) {
    clearerr(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void StringTable::popPinnedStack(lua_State *apLua_State) {
    StringPinner *pNext = m_pinnedStrings->getNext();
    m_pinnedStrings->~StringPinner();
    apLua_State->m_global->m_memory.release(m_pinnedStrings, 296, Alloc_String_Pinner);
    m_pinnedStrings = pNext;
}

void Visitor::visit_children(MemoryManager &) {}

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

int StringTable::naturalPosition(unsigned int auiValue) const {
    return m_data[m_mask & auiValue]->getHash() & m_mask;
}

void CodeGenerator::onSimpleStatementStart() {
    getExpStack().increment();
}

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

void CodeGenerator::onSimpleStatementEnd() {
    getExpStack().decrement();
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

int Debugger::OnPoll(DebugInstance *apDebugInstance) {
    return OnPollCallback(apDebugInstance);
}

static int math_sinh(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, sinhf(x));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksf_ftell(HksFile *file) {
    return ftell(reinterpret_cast<FILE *>(file->m_file));
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaopen_profile(lua_State *apLua_State) {
    hksL_register(apLua_State, "profile", &profile_functions[0], 1);
    return 1;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::GetByIndex(const int index) { return GetByType<const int, 0>(index); }

}}  // namespace hkbInternal::LuaPlus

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

LuaObject LuaObject::RawGetByName(const char *name) { return GetByType<const char *, 1>(name); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int math_tan(lua_State *state) {
    float x = luaL_checknumber(state, 1);
    hksi_lua_pushnumber(state, tanf(x));
    return 1;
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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::RawGetByIndex(const int index) { return GetByType<const int, 1>(index); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::operator[](const char *name) const { return GetByType<const char *, 1>(name); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void luaL_checkany(lua_State *apLua_State, int aiValue) {
    if (hksi_lua_type(apLua_State, aiValue) == -1)
        luaL_argerror(apLua_State, aiValue, "value expected");
}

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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::operator[](const int index) const { return GetByType<const int, 1>(index); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

int hksf_setVbuf(HksFile *file, char *buffer, int mode, unsigned __int64 size) {
    return setvbuf(reinterpret_cast<FILE *>(file->m_file), buffer, mode, size);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace LuaPlus {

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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *hks_getname(lua_State *apLua_State) {
    return hksi_hks_getname(apLua_State);
}

HksFile * hksf_freopen(const char *fileName, const char *mode, HksFile *file) {
    freopen_s(reinterpret_cast<FILE **>(&file->m_file), fileName, mode, reinterpret_cast<FILE *>(file->m_file));
    return file;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onAssignmentNextStart() {
    getExpStack().increment();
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

namespace hkbInternal { namespace hks {

void Visitor::visit_children(Method::Array<HksObject> &arArray) {}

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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *luaL_checklstring(lua_State *apLua_State, int aiValue, unsigned __int64 *apValue) {
    return hksi_luaL_checklstring(apLua_State, aiValue, apValue);
}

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

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaObject LuaObject::GetMetaTable() const {
    LuaObject result(m_state);
    hks_obj_getmetatable(GetCState(), &m_object, &result.m_object);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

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

void Visitor::visit_children(CallStack::ActivationRecord &arActivationRecord) {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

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

LuaObject LuaObject::CreateTable(const char *name) {
    LuaObject result = m_state->CreateTable(0, 0);
    lua_pop(GetCState(), 1);
    SetByType<const char *, const LuaObject &, 0>(name, result);
    return result;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void luaL_checkstack(lua_State *apLua_State, int aiValue, const char *apString) {
    hksi_luaL_checkstack(apLua_State, aiValue, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Visitor::visit_children(ResumeData_CClosure &arResumeData_CClosure) {
    visit_item(arResumeData_CClosure.m_cclosure);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetBoolean(const char *name, const bool value) { SetByType<const char *, const bool, 0>(name, value); }

}}  // namespace hkbInternal::LuaPlus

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

void CodeGenerator::onConditionalStart() {
    getExpStack().increment();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetBoolean(const LuaObject &key, const bool value) { SetByType<const LuaObject &, const bool, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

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

namespace hkbInternal {

void luaL_checktype(lua_State *apLua_State, int aiValue, int aiValue2) {
    hksi_luaL_checktype(apLua_State, aiValue, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

void CodeGenerator::onPrimaryExpressionEnd() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetLightUserData(const int index, void *value) { SetByType<const int, void *, 0>(index, value); }

void LuaObject::SetLightUserData(const LuaObject &key, void *value) { SetByType<const LuaObject &, void *, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal {

void hksL_checktable(lua_State *apLua_State, int aiValue) {
    hksi_hksL_checktable(apLua_State, aiValue);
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

char SafePattern::operator*() {
    if (m_patternCurrent <= m_patternEnd)
        return *m_patternCurrent;
    return 0;
}

}}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNumber(const char *name, const float value) { SetByType<const char *, const float, 0>(name, value); }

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

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetNumber(const LuaObject &key, const float value) { SetByType<const LuaObject &, const float, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void Visitor::visit_children(Method::LocalInfo &arLocalInfo) {
    visit_item(arLocalInfo.name);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace {

bool SafePattern::nextCharIs(char acValue) {
    if (m_patternCurrent < m_patternEnd)
        return m_patternCurrent[1] == acValue;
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

void LuaObject::SetObject(const int index, const LuaObject &value) { SetByType<const int, const LuaObject &, 0>(index, value); }

void LuaObject::SetObject(const LuaObject &key, const LuaObject &value) { SetByType<const LuaObject &, const LuaObject &, 0>(key, value); }

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

static int base_type(lua_State *state) {
    int type = objectType(state->m_apistack.base);
    if (type == LUA_TNONE)
        luaL_argerror(state, 1, "value expected");
    S_API_STACK_PUSH(state, state->m_global->m_staticStringCache.getStringObject(STATIC_STRING_START_TYPE + type));
    return 1;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace {

void SafePattern::operator++() {
    ++m_patternCurrent;
}

}}}  // namespace hkbInternal::hks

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

namespace hkbInternal { namespace hks { namespace {

bool SafePattern::isFinished() const {
    return m_patternCurrent >= m_patternEnd;
}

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

void Parser::parseLocalFunction() {
    m_lexer->readToken();
    checkCurrentToken(0x400022);
    m_acceptor->onLocalFunctionStart();
    m_acceptor->onLocalFunctionName(m_lexer->getCurrentToken().getStr());
    m_lexer->readToken();
    parseFunctionBody(0, m_lexer->getLineNumber());
    m_acceptor->onLocalFunctionEnd();
}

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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_State *hks_newstate(const HksStateSettings &arHksStateSettings) {
    return hksi_hks_newstate(arHksStateSettings);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

Method *Preprocessor::getCompiledFunction() {
    return m_nextAcceptor->getCompiledFunction();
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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

lua_State *lua_newthread(lua_State *apLua_State) {
    return hksi_lua_newthread(apLua_State);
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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_dumpstats(lua_State *apLua_State) {
    hksi_hks_dumpstats(apLua_State);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

void Serializer::persistNil() {}

void Parser::parseField() {
    m_acceptor->onFieldSeparator();
    m_lexer->readToken();
    checkCurrentToken(0x400022);
    m_acceptor->onField(m_lexer->getCurrentToken().getStr());
    m_lexer->readToken();
}

void Parser::parseIndex() {
    unsigned int uiLineNumber = m_lexer->getLineNumber();
    m_lexer->readToken();
    m_acceptor->onIndexStart();
    parseExpression();
    m_acceptor->onIndexEnd();
    checkExectedClosing(91, 93, uiLineNumber);
}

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

void Parser::parseListField() {
    m_acceptor->onConstructorListFieldStart();
    parseExpression();
    m_acceptor->onConstructorListFieldEnd();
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

void CodeGenerator::onIndexEnd() {
    resolveExpressionToValue(getTopExp());
}

void CodeGenerator::onExpressionIndexStart() {
    fixExpressionToAnyRegister(getTopExp());
    getExpStack().increment();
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

void CodeGenerator::onFunctionParamTyped(InternString *apInternString, InternString *apInternString2) {
    HksObjectType eHksObjectType = TNONE;
    const StructProto *pStructProto = 0;
    resolveTypeDecoration(apInternString2, eHksObjectType, pStructProto);
    createLocalVariable(apInternString, getTopFun().m_numParams, eHksObjectType, pStructProto);
    ++getTopFun().m_numParams;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_getinfo(lua_State *apLua_State, const char *apString, lua_Debug *apLua_Debug) {
    return hksi_lua_getinfo(apLua_State, apString, apLua_Debug);
}

void lua_call(lua_State *apLua_State, int aiValue, int aiValue2) {
    hksi_lua_call(apLua_State, aiValue, aiValue2);
}

const char *lua_getlocal(lua_State *apLua_State, lua_Debug *apLua_Debug, int aiValue) {
    return hksi_lua_getlocal(apLua_State, apLua_Debug, aiValue);
}

int hksL_loadbuffer(lua_State *apLua_State, const HksCompilerSettings &arHksCompilerSettings, const char *apString,
                    unsigned __int64 aiValue, const char *apString2) {
    return hksi_hksL_loadbuffer(apLua_State, arHksCompilerSettings, apString, aiValue, apString2);
}

int hksi_luaL_loadbuffer(lua_State *apLua_State, const char *apString, unsigned __int64 aiValue, const char *apString2) {
    return hksi_hksL_loadbuffer(apLua_State, apLua_State->m_global->m_compilerSettings, apString, aiValue, apString2);
}

int luaL_loadbuffer(lua_State *apLua_State, const char *apString, unsigned __int64 aiValue, const char *apString2) {
    return hksi_luaL_loadbuffer(apLua_State, apString, aiValue, apString2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onFunctionArgumentsStart() {
    getExpStack().increment();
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

void BytecodeReader::signalError(const char *apString) {
    hksi_lua_pushfstring(m_state, "%s: %s in precompiled chunk", m_chunkName, apString);
}

LookaheadReader::LookaheadReader(lua_State *apLua_State, const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer) :
                                 m_state(apLua_State), m_reader(apValue), m_userData(apBuffer), m_read(1) {
    m_lastReadData = apValue(apLua_State, apBuffer, &m_lastReadSize);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_pcall(lua_State *apLua_State, int aiValue, int aiValue2, int aiValue3) {
    return hksi_lua_pcall(apLua_State, aiValue, aiValue2, aiValue3);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int luaL_optinteger(lua_State *apLua_State, int aiValue, int aiValue2) {
    if (hksi_lua_isnone(apLua_State, aiValue) == 0 && hksi_lua_isnil(apLua_State, aiValue) == 0)
        return luaL_checkinteger(apLua_State, aiValue);
    return aiValue2;
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

int LookaheadReader::hasNextByte() const {
    if (m_lastReadData && m_lastReadSize > 0)
        return 1;
    return 0;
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

int luaopen_debug(lua_State *apLua_State) {
    hksL_register(apLua_State, "debug", &debug_functions[0], 1);
    return 1;
}

const char *lua_setlocal(lua_State *apLua_State, lua_Debug *apLua_Debug, int aiValue) {
    return hksi_lua_setlocal(apLua_State, apLua_Debug, aiValue);
}

char *luaL_prepbuffer(luaL_Buffer *apLuaL_Buffer) {
    return hksi_luaL_prepbuffer(apLuaL_Buffer);
}

int lua_gc(lua_State *apLua_State, int aiValue, int aiValue2) {
    return hksi_lua_gc(apLua_State, aiValue, aiValue2);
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

int hks_dump(lua_State *apLua_State, int (*apValue)(lua_State *, const void *, unsigned __int64, void *), void *apBuffer,
             HksBytecodeStrippingLevel aeHksBytecodeStrippingLevel) {
    return hksi_hks_dump(apLua_State, apValue, apBuffer, aeHksBytecodeStrippingLevel);
}

int hksi_lua_dump(lua_State *apLua_State, int (*apValue)(lua_State *, const void *, unsigned __int64, void *), void *apBuffer) {
    return hksi_hks_dump(apLua_State, apValue, apBuffer, HKS_BYTECODE_STRIPPING_NONE);
}

int lua_dump(lua_State *apLua_State, int (*apValue)(lua_State *, const void *, unsigned __int64, void *), void *apBuffer) {
    return hksi_hks_dump(apLua_State, apValue, apBuffer, HKS_BYTECODE_STRIPPING_NONE);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

namespace hkbInternal { namespace hks { namespace StructUtil {

const StructProto *findProto(lua_State *apLua_State, unsigned int auiValue) {
    return apLua_State->m_global->m_protoList.m_protoList[auiValue + -1];
}

}}}  // namespace hkbInternal::hks::StructUtil

namespace hkbInternal {

void hksi_hks_profile(lua_State *apLua_State, int aiValue) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks { namespace StructUtil {

const StructProto *findProtoSafe(lua_State *apLua_State, unsigned int auiValue) {
    if (auiValue != 0 && auiValue <= apLua_State->m_global->m_protoList.m_protoSize)
        return apLua_State->m_global->m_protoList.m_protoList[auiValue + -1];
    return 0;
}

int canAddAnotherProto(lua_State *apLua_State) {
    return static_cast<unsigned short>(apLua_State->m_global->m_protoList.m_protoSize + 1) < 1024 ? 1 : 0;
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

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksi_lua_load(lua_State *apLua_State, const char *(*apValue)(lua_State *, void *, unsigned __int64 *), void *apBuffer,
                  const char *apString) {
    return hksi_hks_load(apLua_State, apLua_State->m_global->m_compilerSettings, apValue, apBuffer, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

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

void CodeGenerator::onReturnEmpty() {
    appendReturn(0, 0);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_profile(lua_State *apLua_State, int aiValue) {}

void hks_pushcclosure(lua_State *apLua_State, int (*apValue)(lua_State *), int aiValue, const char *apString, int aiValue2, int aiValue3) {
    hksi_hks_pushcclosure(apLua_State, apValue, aiValue, apString, aiValue2, aiValue3);
}

void hksi_hks_tick(lua_State *apLua_State) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onLocalDefStart() {
    getExpStack().increment();
    getTopFun().m_localsLHSCount = 0;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

const char *hksi_luaL_typename(lua_State *apLua_State, int aiValue) {
    return hksi_lua_typename(apLua_State, hksi_lua_type(apLua_State, aiValue));
}

void hks_tick(lua_State *apLua_State) {}

const char *luaL_typename(lua_State *apLua_State, int aiValue) {
    return hksi_luaL_typename(apLua_State, aiValue);
}

int hksi_luaL_typerror(lua_State *apLua_State, int aiValue, const char *apString) {
    return hksi_luaL_argerror(apLua_State, aiValue, hksi_lua_pushfstring(apLua_State, "%s expected, got %s", apString,
        hksi_luaL_typename(apLua_State, aiValue)));
}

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

void CodeGenerator::onLocalFunctionStart() {}

void Parser::enterLevel() {
    if (m_numLevels > 127)
        signalError("chunk has too many syntax levels");
    ++m_numLevels;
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

void Parser::leaveLevel() {
    --m_numLevels;
}

void CodeGenerator::onFunctionStart() {
    getExpStack().increment();
}

void CodeGenerator::onFunctionNameParsed() {
    getExpStack().increment();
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

void CodeGenerator::onRepeatConditionalStart() {}

void CodeGenerator::onRepeatConditionalEnd() {}

void CodeGenerator::onForStart() {
    enterBlock(1);
}

void CodeGenerator::onForEnd() {
    leaveBlock();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hksL_loadstring(lua_State *apLua_State, const HksCompilerSettings &arHksCompilerSettings, const char *apString) {
    return hksi_hksL_loadstring(apLua_State, arHksCompilerSettings, apString);
}

int hksi_luaL_loadstring(lua_State *apLua_State, const char *apString) {
    return hksi_hksL_loadstring(apLua_State, apLua_State->m_global->m_compilerSettings, apString);
}

void lua_concat(lua_State *apLua_State, int aiValue) {
    hksi_lua_concat(apLua_State, aiValue);
}

int luaL_loadstring(lua_State *apLua_State, const char *apString) {
    return hksi_luaL_loadstring(apLua_State, apString);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onForListIteratorsEnd() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void lua_createtable(lua_State *apLua_State, int aiValue, int aiValue2) {
    hksi_lua_createtable(apLua_State, aiValue, aiValue2);
}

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

void CodeGenerator::onForNumericIterator(InternString *apInternString) {
    createLocalVariable(apInternString, 3, TNONE, 0);
}

void CodeGenerator::onForNumericInitValueStart() {}

void CodeGenerator::onForNumericInitValueEnd() {}

void CodeGenerator::onForNumericLimitValueStart() {}

void CodeGenerator::onForNumericLimitValueEnd() {}

void CodeGenerator::onForNumericStepValueStart() {}

void CodeGenerator::onForNumericEnd() {
    getTopFun().m_loopStack.decrement();
}

void CodeGenerator::onForBody() {
    updateBlockVars(3);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int hks_error(lua_State *apLua_State, HksError aeHksError) {
    return hksi_hks_error(apLua_State, aeHksError);
}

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

void CodeGenerator::onWhileConditionEnd() {
    enterBlock(1);
}

void CodeGenerator::onWhileBodyStart() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksL_checkstruct(lua_State *apLua_State, int aiValue, const char *apString, int aiValue2) {
    hksi_hksL_checkstruct(apLua_State, aiValue, apString, aiValue2);
}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void CodeGenerator::onIfBranch() {}

void CodeGenerator::onIfThenEnd() {}

void HashTable::assertCanUseForReffing(lua_State *apLua_State) const {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

int lua_resume(lua_State *apLua_State, int aiValue) {
    return hksi_lua_resume(apLua_State, aiValue);
}

int lua_yield(lua_State *apLua_State, int aiValue) {
    return hksi_lua_yield(apLua_State, aiValue);
}

void lua_setallocf(lua_State *apLua_State, void *(*apValue)(void *, void *, unsigned __int64, unsigned __int64), void *apBuffer) {
    hksi_lua_setallocf(apLua_State, apValue, apBuffer);
}

void hksi_hks_graphheap(lua_State *apLua_State, const char *apString) {
    hks::HeapVisualizer kHeapVisualizer(apLua_State, apString);
}

void hks_graphheap(lua_State *apLua_State, const char *apString) {
    hksi_hks_graphheap(apLua_State, apString);
}

void hks_memorystats(lua_State *apLua_State, const char *apString) {
    hksi_hks_memorystats(apLua_State, apString);
}

int hksi_hks_debugbreakpoint(lua_State *apLua_State, const char *apString) {
    return 0;
}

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

int CodeGenerator::isNumeralExpression(const CodeGenerator::ExpDescription &arExpDescription) const {
    if (arExpDescription.m_kind == VKNUM && arExpDescription.m_trueExitsJumpList == -1 && arExpDescription.m_falseExitsJumpList == -1)
        return 1;
    return 0;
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

void GarbageCollector::profileDumpAllocations() const {}

void GarbageCollector::setWeights(const HksGcWeights &arHksGcWeights) {
    m_costs = arHksGcWeights;
    m_unit = m_costs.calculateScale();
}

void CodeGenerator::resolveExpressionToValue(CodeGenerator::ExpDescription &arExpDescription) {
    if (hasJumps(arExpDescription) != 0)
        fixExpressionToAnyRegister(arExpDescription);
    else
        transformToRegister(arExpDescription);
}

int CodeGenerator::hasMultipleReturn(const CodeGenerator::ExpDescription &arExpDescription) const {
    return arExpDescription.m_kind >= VCALL && arExpDescription.m_kind <= VVARARG ? 1 : 0;
}

void CodeGenerator::freeTempRegister(unsigned int auiValue) {
    if ((auiValue & 0x100) == 0 && auiValue >= getTopFun().m_numActiveLocals)
        --getTopFun().m_firstFreeReg;
}

void CodeGenerator::transformToAnyRegister(CodeGenerator::ExpDescription &arExpDescription) {
    if (arExpDescription.m_kind != VNONRELOC) {
        growStack(1);
        transformToRegister(arExpDescription, getTopFun().m_firstFreeReg - 1);
    }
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

void CodeGenerator::checkCondition(int aiValue, const char *apString) {
    if (aiValue == 0)
        signalError(apString);
}

HksDynamicDestructVector<CodeGenerator::ExpDescription, 8, 2> &CodeGenerator::getExpStack() const {
    return getTopFun().m_expressionStack;
}

void CodeGenerator::onEnterBlock(int aiValue) {
    enterBlock(aiValue);
}

void CodeGenerator::onLeaveBlock() {
    leaveBlock();
}

void CodeGenerator::appendReturn(unsigned int auiValue, unsigned int auiValue2) {
    appendCodeABC(HKS_OPCODE_RETURN, auiValue, auiValue2 + 1, 0);
}

unsigned int CodeGenerator::appendCodeLiteral(unsigned int auiValue) {
    return appendCode(auiValue, m_stateInterface->getLastLine());
}

void CodeGenerator::checkLimit(unsigned int auiValue, unsigned int auiValue2, const char *apString) {
    if (auiValue > auiValue2)
        signalLimitExceeded(auiValue2, apString);
}

unsigned int CodeGenerator::resolveConstantBool(int aiValue) {
    HksObject kHksObject;
    kHksObject.t = 1;
    kHksObject.v.native = aiValue;
    return resolveConstant(&kHksObject);
}

unsigned int CodeGenerator::resolveConstant(InternString *apInternString) {
    HksObject kHksObject;
    kHksObject.t = 4;
    kHksObject.v.cClosure = reinterpret_cast<cclosure *>(apInternString);
    return resolveConstant(&kHksObject);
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

int CodeGenerator::hasJumps(const CodeGenerator::ExpDescription &arExpDescription) const {
    return arExpDescription.m_trueExitsJumpList != arExpDescription.m_falseExitsJumpList ? 1 : 0;
}

unsigned int CodeGenerator::emitLabelledLoadbool(unsigned int auiValue, int aiValue, int aiValue2) {
    emitCurrentLabel();
    return appendCodeABC(HKS_OPCODE_LOADBOOL, auiValue, aiValue != 0, aiValue2);
}

void CodeGenerator::patchJumpsToHere(int aiValue) {
    emitCurrentLabel();
    concatJumpLists(getTopFun().m_listJpc, aiValue);
}

void CodeGenerator::patchJumpList(int aiValue, int aiValue2) {
    if (aiValue2 == getTopFun().m_instructions.getSize())
        patchJumpsToHere(aiValue);
    else
        patchJumpListAux(aiValue, aiValue2, 255, aiValue2);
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

}}  // namespace hkbInternal::hks
