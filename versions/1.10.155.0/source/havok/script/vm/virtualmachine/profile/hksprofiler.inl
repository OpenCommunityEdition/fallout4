#pragma once
#include "havok/script/vm/virtualmachine/profile/hksprofiler.h"

namespace hkbInternal {

namespace hks {

// This build has no profiler.
namespace Profiler {

inline void CallCFunction(lua_State *, const cclosure *) {}
inline void ReturnCFunction(lua_State *) {}
inline void CallIFunction(lua_State *, const HksClosure *) {}
inline void ReturnIFunction(lua_State *) {}
inline void TailCallCFunction(lua_State *, const cclosure *) {}
inline void TailCallIFunction(lua_State *, const HksClosure *) {}
inline void EnterState(lua_State *) {}
inline void AllocateMem(lua_State *, void *, AllocTypes, unsigned __int64) {}
inline void FreeMem(lua_State *, const void *, AllocTypes, unsigned __int64) {}
inline void YieldCoro(lua_State *) {}
inline void JumpOut(lua_State *, int) {}
inline void GCExit(lua_State *) {}
inline void DbgEnter(lua_State *) {}
inline void DbgExit(lua_State *) {}
inline void IFuncDetails(lua_State *, const Method *) {}
inline void ThreadDetails(lua_State *) {}
inline void GCPhaseChange(lua_State *, ProfGCPhases) {}
inline void GCCall(lua_State *, GC_Call_Type, int) {}
inline void EnterCompiler(lua_State *) {}
inline void ExitCompiler(lua_State *) {}
inline void AddCFunction(lua_State *, const cclosure *) {}
inline void Hazard_TableRehash(lua_State *, HashTable *) {}
inline void Hazard_StringConcat(lua_State *) {}
inline void Hazard_VarArgs(lua_State *) {}

}  // namespace Profiler

}  // namespace hks

}  // namespace hkbInternal
