#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/memorymanager.h"
#include "havok/havokenums.h"
#include "havok/script/vm/debugger/breakpoint.h"
#include "havok/script/vm/debugger/debugger.h"
#include "havok/script/vm/debugger/debuginstance.h"
#include "havok/script/vm/debugger/nettransport.h"
#include "havok/script/vm/luaplus/luaobject.h"
#include "havok/script/vm/luaplus/luastate.h"
#include "havok/script/vm/luaplus/luastateoutfile.h"
#include "havok/script/vm/virtualmachine/apistackcheck.h"
#include "havok/script/vm/virtualmachine/compiler/compilerreader.h"
#include "havok/script/vm/virtualmachine/kernel/interpreter.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-serialize.local.h"
#include "havok/script/vm/virtualmachine/lib/lib-string-regex.local.h"
#include "havok/script/vm/virtualmachine/memory/garbagecollector.h"
#include "havok/script/vm/virtualmachine/memory/memorymanager.h"
#include "havok/script/vm/virtualmachine/memoryutils.local.h"
#include "havok/script/vm/virtualmachine/profile/instructionprofiler.local.h"
#include "havok/script/vm/virtualmachine/serialization/serializer.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/string/internstring.h"
#include "havok/script/vm/virtualmachine/visitors/heapassertions.h"

namespace hkbInternal { const char *hksi_luaL_typename(lua_State *, int); }
namespace hkbInternal { int hksi_hksL_loadstring(lua_State *, const HksCompilerSettings &, const char *); }
namespace hkbInternal { namespace LuaPlus { extern void (*g_errorFunction)(lua_State *, const char *); } }
namespace hkbInternal { void lua_close(lua_State *); }
namespace hkbInternal { int hks_obj_setmetatable(lua_State *, const HksObject *, const HksObject *); }

namespace hkbInternal { namespace hks {

HeapAssertions::~HeapAssertions() {
    run();
}

IProfiler::~IProfiler() {}

ApiStackCheck::~ApiStackCheck() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void RegisterErrorCallback(void (*apValue)(lua_State *, const char *)) {
    g_errorFunction = apValue;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

CompilerReader::~CompilerReader() {}

WithBalancedStack::~WithBalancedStack() {
    if (m_state->m_error != HKS_THROWING_ERROR)
        m_state->m_error = m_error;
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaState::Destroy(LuaState *apLuaState) {
    lua_close(reinterpret_cast<lua_State *>(apLuaState));
}

LuaState::LuaState(lua_State *apLua_State) {}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void netTransport::packetHeader::checkSentinel() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

LuaState::~LuaState() {}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

StringReader::~StringReader() {
    m_state->m_global->m_memory.release(m_data, m_dataSize, Alloc_Serialize_StringReader);
}

const hksInstruction *getNextInstruction(const Method *apMethod, const hksInstruction *apHksInstruction, unsigned __int64 aiValue) {
    return &apHksInstruction[aiValue];
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

bool LuaStateOutFile::Assign(HksFile *apHksFile) {
    m_file = apHksFile;
    m_fileOwner = false;
    return true;
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

void GettableProfiler::NodeC::inc(unsigned int auiValue) {
    ++m_freq[auiValue];
}

void GarbageCollector::decrementCounter(int aiValue) {
    m_stepsLeft -= aiValue;
}

void MemoryManager::releaseAllMethods() {}

GettableProfiler::NodeB::NodeB() {
    unsigned __int64 uiValue = 0;
    do {
        m_children[uiValue] = 0;
        m_mtFreq[uiValue] = 0;
        ++uiValue;
    } while (static_cast<__int64>(uiValue) < 14);
}

int StringTable::isEmptySlot(unsigned int auiValue) const {
    return !m_data[m_mask & auiValue];
}

void *getMemoryNoSweepAllocator::allocate(MemoryManager &arMemoryManager, unsigned __int64 aiValue, AllocTypes aeAllocTypes) {
    return arMemoryManager.allocateNonSweptMemory(aiValue, aeAllocTypes);
}

void *getMemoryNoHeaderAllocator::allocate(MemoryManager &arMemoryManager, unsigned __int64 aiValue, AllocTypes aeAllocTypes) {
    return arMemoryManager.allocateNoHeader(aiValue, aeAllocTypes);
}

int GarbageCollector::decrementNeedJump(int aiValue) {
    if (m_stepsLeft - aiValue < m_target)
        return 1;
    m_stepsLeft -= aiValue;
    return 0;
}

void *getMemoryAllocator::allocate(MemoryManager &arMemoryManager, unsigned __int64 aiValue, AllocTypes aeAllocTypes) {
    return arMemoryManager.allocate(aiValue, aeAllocTypes);
}

float OpcodeAdd::go(float afValue, float afValue2) {
    return afValue + afValue2;
}

float OpcodeSub::go(float afValue, float afValue2) {
    return afValue - afValue2;
}

float OpcodeMul::go(float afValue, float afValue2) {
    return afValue * afValue2;
}

float OpcodeDiv::go(float afValue, float afValue2) {
    return afValue / afValue2;
}

float OpcodePow::go(float afValue, float afValue2) {
    return powf(afValue, afValue2);
}

float OpcodeUnm::go(float afValue, float afValue2) {
    return -afValue;
}

int BreakpointList::OnMethodAdded(Method *apMethod) {
    return ValidateContainedBreakpoints(true, apMethod);
}

int BreakpointList::OnMethodRemoved(Method *apMethod) {
    return ValidateContainedBreakpoints(false, apMethod);
}

void regexCheckPredefinedSets() {}

void DebugInstance::LuaFunctionCall(lua_State *apLua_State) {
    if (m_DebuggerLevel == 0)
        SteppingCallHandler(apLua_State);
}

void Debugger::RemoveBreakpoint(Breakpoint *apBreakpoint) {
    m_breakpoints.Remove(apBreakpoint);
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace LuaPlus {

void LuaObject::SetMetaTable(const LuaObject &arLuaObject) {
    hks_obj_setmetatable(reinterpret_cast<lua_State *>(m_state), &m_object, &arLuaObject.m_object);
}

}}  // namespace hkbInternal::LuaPlus

namespace hkbInternal { namespace hks {

int DebugInstance::isActive() const {
    return m_owner->isActive();
}

}}  // namespace hkbInternal::hks

namespace hkbInternal { namespace hks { namespace {

void SafePattern::operator++() {
    ++m_patternCurrent;
}

bool SafePattern::isFinished() const {
    return m_patternCurrent >= m_patternEnd;
}

}}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hks_obj_assertCanUseForReffing(lua_State *apLua_State, const HksObject *apHksObject) {}

}  // namespace hkbInternal

namespace hkbInternal { namespace hks {

void Debugger::SendValidateBreakpoint(Breakpoint *apBreakpoint, bool abValue) {}

void Serializer::persistNil() {}

}}  // namespace hkbInternal::hks

namespace hkbInternal {

void hksi_hks_profile(lua_State *apLua_State, int aiValue) {}

void hksi_hks_tick(lua_State *apLua_State) {}

const char *luaL_typename(lua_State *apLua_State, int aiValue) {
    return hksi_luaL_typename(apLua_State, aiValue);
}

int hksL_loadstring(lua_State *apLua_State, const HksCompilerSettings &arHksCompilerSettings, const char *apString) {
    return hksi_hksL_loadstring(apLua_State, arHksCompilerSettings, apString);
}

}  // namespace hkbInternal
