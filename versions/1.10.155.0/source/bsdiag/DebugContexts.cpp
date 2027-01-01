#include <windows.h>
#include "bsdiag/debugcontexts.h"

AutoDebugContext::AutoDebugContext(DEBUG_CONTEXT aeContext) {
    eOldContext = DEBUG_CONTEXT_NONE;
    Enter(aeContext);
}

AutoDebugContext::~AutoDebugContext() {
    Leave();
}

DebugContextTracker::DebugContextTracker() {}

void DebugContextTracker::SetupDebugContexts() {}

int DebugContextTracker::GetCurrentThreadIndex() const {
    return GetThreadIndexByThreadID(GetCurrentThreadId());
}

void DebugContextTracker::SetDebugContext(DEBUG_CONTEXT context) {
    unsigned long ulCurrentThreadId = GetCurrentThreadId();
    pDebugContextA[GetThreadIndexByThreadID(ulCurrentThreadId)] = context;
}

void DebugContextTracker::SetDebugContext(unsigned int aiThreadID, DEBUG_CONTEXT context) {
    pDebugContextA[GetThreadIndexByThreadID(aiThreadID)] = context;
}

DEBUG_CONTEXT DebugContextTracker::GetDebugContext() const {
    return pDebugContextA[GetThreadIndexByThreadID(GetCurrentThreadId())];
}

DEBUG_CONTEXT DebugContextTracker::GetDebugContext(unsigned int aiThreadID) const {
    return pDebugContextA[GetThreadIndexByThreadID(aiThreadID)];
}
