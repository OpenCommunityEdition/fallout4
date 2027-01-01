#pragma once
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/kernel/method.h"
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/vm-functions.local.h"

namespace hkbInternal {

namespace hks {

// This build calls no hooks while it runs bytecode.
inline bool HOOKEXISTS(const lua_State *) { return false; }
inline void LOCKHOOK(lua_State * state) { state->m_debugHook.m_inuse = true; }
inline void UNLOCKHOOK(lua_State * state) { state->m_debugHook.m_inuse = false; }

inline bool isInMethod(const hksInstruction * pc, const hksInstruction * first, const hksInstruction * end) { return pc && pc >= first && pc <= end; }

// The instructions of an unknown line count as the same line.
__forceinline bool sameLine(const Method * method, const hksInstruction * previous, const hksInstruction * current) {
    if (!method->m_debug || method->m_debug->lineInfo.size == 0)
        return true;
    if (current < previous)
        return false;
    const hksInstruction * first = method->instructions.data;
    const hksInstruction * end = first + method->instructions.size;
    if (!isInMethod(previous, first, end) || !isInMethod(current, first, end))
        return false;
    return method->m_debug->lineInfo.data[previous - first] == method->m_debug->lineInfo.data[current - first];
}

inline void debug_hook(lua_State *, int, const hksInstruction *, HksObject *&) {}
inline void debug_hook(lua_State *, int, const hksInstruction *) {}
inline void debug_checkLineAndCount(lua_State *, const HksClosure *, const hksInstruction *, HksObject *&) {}

}  // namespace hks

}  // namespace hkbInternal
