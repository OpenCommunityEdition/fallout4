#pragma once
#include "havok/havokenums.h"

namespace hkbInternal {

struct lua_State;

namespace hks {

struct cclosure;
struct HashTable;
struct HksClosure;
struct Method;

namespace Profiler {

enum ProfGCPhases {
    GC_Starting,
    GC_MainStateMarking,
    GC_VisitStack,
    GC_GreyStack,
    GC_SafeValue,
    GC_LuaPlus,
    GC_StateStacks,
    GC_CompilerDataStructures,
    GC_StructProtos,
    GC_ProcessCoroutines,
    GC_CleanWeakTables,
    GC_UserdataFinalization,
    GC_ProcessInternList,
    GC_Sweeping,
    GC_Finished,
    NumProGCPhases,
};

void CallCFunction(lua_State *, const cclosure *);
void ReturnCFunction(lua_State *);
void CallIFunction(lua_State *, const HksClosure *);
void ReturnIFunction(lua_State *);
void TailCallCFunction(lua_State *, const cclosure *);
void TailCallIFunction(lua_State *, const HksClosure *);
void EnterState(lua_State *);
void AllocateMem(lua_State *, void *, AllocTypes, unsigned __int64);
void FreeMem(lua_State *, const void *, AllocTypes, unsigned __int64);
void YieldCoro(lua_State *);
void JumpOut(lua_State *, int);
void GCExit(lua_State *);
void DbgEnter(lua_State *);
void DbgExit(lua_State *);
void IFuncDetails(lua_State *, const Method *);
void ThreadDetails(lua_State *);
void GCPhaseChange(lua_State *, ProfGCPhases);
void GCCall(lua_State *, GC_Call_Type, int);
void EnterCompiler(lua_State *);
void ExitCompiler(lua_State *);
void AddCFunction(lua_State *, const cclosure *);
void Hazard_TableRehash(lua_State *, HashTable *);
void Hazard_StringConcat(lua_State *);
void Hazard_VarArgs(lua_State *);

}  // namespace Profiler

}  // namespace hks

}  // namespace hkbInternal

#include "havok/script/vm/virtualmachine/profile/hksprofiler.inl"
