#pragma once
#include <setjmp.h>
#include "havok/script/vm/virtualmachine/state.h"
#include "havok/script/vm/virtualmachine/vm-functions.local.h"

namespace hkbInternal {

namespace hks {

typedef void (*ProtectedFunction)(lua_State *, void *, int, const hksInstruction *);

inline void statePushCallsite(lua_State * state, CallSite * callSite) {
    callSite->m_prev = state->m_callsites;
    state->m_callsites = callSite;
}

inline void statePopCallsite(lua_State * state) { state->m_callsites = state->m_callsites->m_prev; }

inline void vm_call(lua_State * state, int numArgs, int numResults, const hksInstruction * pc) {
    vm_call_internal(state, reinterpret_cast<void *>(static_cast<__int64>(numArgs)), numResults, pc);
}

inline int runProtected(lua_State * state, ProtectedFunction function, void * data, int numResults) {
    CallSite callSite;
    statePushCallsite(state, &callSite);
    int status = setjmp(callSite.m_jumpBuffer);
    if (status == 0)
        function(state, data, numResults, 0);
    else
        state->m_error = HKS_NO_ERROR;
    statePopCallsite(state);
    return status;
}

}  // namespace hks

}  // namespace hkbInternal
