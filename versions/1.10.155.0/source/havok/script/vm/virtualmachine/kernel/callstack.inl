#pragma once
#include "havok/script/vm/platform/hksutil.h"
#include "havok/script/vm/virtualmachine/kernel/callstack.h"
#include "havok/script/vm/virtualmachine/kernel/closure.h"
#include "havok/script/vm/virtualmachine/state.h"

namespace hkbInternal {

namespace hks {

inline void CallStack::scrubRecord(ActivationRecord &) {}

inline void CallStack::checkInvariants(lua_State *) const {}

inline CallStack::ActivationRecord & CallStack::pushRecord(lua_State * state) {
    ActivationRecord * record = m_current + 1;
    if (record == m_lastrecord) {
        grow(state);
        record = m_current + 1;
    }
    m_current = record;
    return *record;
}

inline void CallStack::popRecord(ActivationRecord * record) { m_current = record - 1; }

// Moves the additional arguments of a function with variable arguments below its frame, and sets what was not given to nil.
__forceinline HksObject * CallStack::adjustLuaParams(lua_State * state, HksClosure * closure, HksObject * function, HksObject * top) {
    const int numArguments = static_cast<int>(top - function);
    const int numParams = closure->m_cache.num_params;
    const int numRegisters = closure->m_cache.m_numRegisters;
    HksObject * needed = top + numRegisters + 1;
    if (needed > state->m_apistack.alloc_top) {
        const __int64 functionIndex = function - state->m_apistack.bottom;
        const __int64 topIndex = top - state->m_apistack.bottom;
        growApiStack(state, static_cast<int>(needed - state->m_apistack.top));
        function = state->m_apistack.bottom + functionIndex;
        top = state->m_apistack.bottom + topIndex;
    }
    HksObject * base = function + 1;
    if (closure->m_cache.m_flags & 2) {
        const int numVarargs = ktl::kmax(static_cast<int>(top - numParams - base), 0);
        if (numVarargs) {
            m_current->m_numVarargs = static_cast<short>(numVarargs);
            ktl::krotate(function, numArguments, numVarargs);
            base += numVarargs;
        }
        if (closure->m_cache.m_flags & 4)
            createArgTable(state, closure, base + numParams, function);
        else
            base[numParams].t = TNIL;
    }
    state->m_apistack.base = base;
    for (HksObject * end = base + numParams; top < end; ++top)
        top->t = TNIL;
    state->m_apistack.top = base + numRegisters;
    return base;
}

template <int IS_LUA>
__forceinline HksObject * CallStack::functionCall_forceinlined(lua_State * state, int numExpectedReturns, HksObject * function, HksObject * top, const hksInstruction * returnAddress) {
    ActivationRecord & record = pushRecord(state);
    record.m_base = state->m_apistack.base;
    record.m_tailCallDepth = 0;
    record.m_numVarargs = 0;
    record.m_numExpectedReturns = numExpectedReturns;
    record.m_returnAddress = returnAddress;
    if (IS_LUA)
        return adjustLuaParams(state, function->v.closure, function, top);
    HksObject * base = function + 1;
    state->m_apistack.base = base;
    state->m_apistack.top = top;
    if (static_cast<int>(state->m_apistack.alloc_top - top) < 20) {
        state->m_callStack.growApiStack(state, 20);
        base = state->m_apistack.base;
    }
    return base;
}

template <int IS_LUA>
inline HksObject * CallStack::functionCall(lua_State * state, int numExpectedReturns, HksObject * function, HksObject * top, const hksInstruction * returnAddress) {
    return functionCall_forceinlined<IS_LUA>(state, numExpectedReturns, function, top, returnAddress);
}

__forceinline HksObject * CallStack::functionReturn(lua_State * state, int numReturns, HksObject * results, bool isLua) {
    HksClosure * closure;
    const hksInstruction * returnAddress;
    return functionReturn(state, numReturns, results, isLua, closure, returnAddress);
}

inline void CallStack::saveCurrentPC(const hksInstruction *) {}
inline HksObject * CallStack::getCurrentFunction(lua_State * state) const { return state->m_apistack.base - 1; }
inline HksClosure * CallStack::getCurrentLuaFunction(lua_State * state) const { return getCurrentFunction(state)->v.closure; }
inline int CallStack::getCurrentNumVarArgs() const { return m_current->m_numVarargs; }

inline void CallStack::beginCHook(const hksInstruction * returnAddress) {
    m_hook_return_addr = returnAddress;
    m_hook_level = getLevel();
}

inline void CallStack::endCHook() {
    m_hook_return_addr = 0;
    m_hook_level = -2;
}

// Returns to the function below, whose frame gets the results at the place of the function that was called.
__forceinline HksObject * CallStack::functionReturn(lua_State * state, int numReturns, HksObject * results, bool isLua, HksClosure *& closure, const hksInstruction *& returnAddress) {
    ActivationRecord * record = m_current;
    const unsigned int numExpected = record->m_numExpectedReturns;
    const unsigned int count = ktl::kmin<unsigned int>(static_cast<unsigned int>(state->m_apistack.top - results), numReturns, numExpected);
    HksObject * target = state->m_apistack.base - (record->m_numVarargs + 1);
    for (unsigned int i = 0; i < count; ++i)
        target[i] = results[i];
    HksObject * base = record->m_base;
    HksClosure * caller = 0;
    if (isLua)
        caller = base[-1].v.closure;
    HksObject * top;
    if (numExpected != -1) {
        top = isLua ? base + caller->m_cache.m_numRegisters + record->m_numVarargs : target + numExpected;
        for (HksObject * object = target + count; object < top; ++object)
            object->t = TNIL;
    } else {
        top = target + count;
    }
    closure = caller;
    returnAddress = record->m_returnAddress;
    state->m_apistack.base = base;
    state->m_apistack.top = top;
    popRecord(record);
    return base;
}

template <int IS_LUA>
inline HksObject * CallStack::cFunctionReturn(lua_State * state, int numReturns) {
    ActivationRecord * record = m_current;
    const unsigned int numExpected = record->m_numExpectedReturns;
    const unsigned int count = ktl::kmin<unsigned int>(numReturns, numExpected);
    const HksObject * results = state->m_apistack.top - static_cast<unsigned int>(numReturns);
    HksObject * target = state->m_apistack.base - 1;
    for (unsigned int i = 0; i < count; ++i)
        target[i] = results[i];
    HksObject * base = record->m_base;
    HksObject * top;
    if (numExpected != -1) {
        top = IS_LUA ? base + base[-1].v.closure->m_cache.m_numRegisters : target + numExpected;
        for (HksObject * object = target + count; object < top; ++object)
            object->t = TNIL;
    } else {
        top = target + count;
    }
    state->m_apistack.top = top;
    state->m_apistack.base = base;
    popRecord(record);
    return base;
}

}  // namespace hks

}  // namespace hkbInternal
