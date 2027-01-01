#include "bscore/memorymanager.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/win32/bscoreutils_win32.inl"

// Only the beta has this: what each thread allocates memory for. In the final build the context is a thread variable, see the header.
#ifdef BETAVERSION

#undef BS_FILE
#define BS_FILE "MemoryContextTracker.cpp"

void AutoMemContext::Enter(MEM_CONTEXT memContext, bool overridable, const char *apFile, int aiLine) {
    MemoryContextTracker &rTracker = MemoryManager::Instance().GetContextTracker();
    unsigned int uiInd = rTracker.GetCurrentThreadIndex();
    if (rTracker.IsMemContextChangableByThreadIndex(uiInd)) {
        uiThreadIndex = uiInd;
        iOldMemContext = rTracker.GetMemContextByThreadIndex(uiInd);
        iNewMemContext = memContext;
        rTracker.SetMemContextByThreadIndex(uiThreadIndex, memContext);
        rTracker.SetMemContextChangableByThreadIndex(uiThreadIndex, overridable);
    } else {
        // The context around this one may not be changed: Leave has nothing to do.
        iOldMemContext = MC_TOTAL;
        iNewMemContext = MC_TOTAL;
    }
}

void AutoMemContext::Leave() {
    if (iOldMemContext != MC_TOTAL) {
        MemoryContextTracker &rTracker = MemoryManager::Instance().GetContextTracker();
        BSASSERT(56, uiThreadIndex == rTracker.GetCurrentThreadIndex(), "Unmatching threads");
        BSASSERT(57, iNewMemContext == rTracker.GetMemContextByThreadIndex(rTracker.GetCurrentThreadIndex()), "Not matching contexts");
        rTracker.SetMemContextByThreadIndex(uiThreadIndex, iOldMemContext);
        rTracker.SetMemContextChangableByThreadIndex(uiThreadIndex, true);
        iOldMemContext = MC_TOTAL;
    }
}

MemoryContextTracker::MemoryContextTracker() { Initialize(); }

void MemoryContextTracker::Initialize() {
    for (unsigned int i = 0; i < uiMAX_THREADS; ++i) {
        iMemContextA[i] = MC_CORE_UNKNOWN;
        bMemContextChangableA[i] = true;
    }
    for (int i = 0; i < MC_TOTAL; ++i)
        uiCurrentCheckPointA[i] = 0;
    for (int i = 0; i < MC_TOTAL; ++i)
        bStackTraceEnabledA[i] = true;
}

// The id is not used: a thread gets its index at its first call. Those after the 95th share the last one.
unsigned int MemoryContextTracker::GetThreadIndexByThreadID(unsigned int auiThreadID) {
    static __declspec(thread) unsigned int uiThreadIndex = 0xFFFFFFFF;
    static volatile unsigned int uiNumThreads = 0;
    if (uiThreadIndex == 0xFFFFFFFF)
        uiThreadIndex = BSMIN(BSAtomicIncrement(uiNumThreads), uiMAX_THREADS - 1);
    return uiThreadIndex;
}

unsigned int MemoryContextTracker::GetCurrentThreadIndex() { return GetThreadIndexByThreadID(BSGetCurrentThreadID()); }

void MemoryContextTracker::SetMemContext(MEM_CONTEXT aeContext) {
    unsigned int uiThreadIdx = GetCurrentThreadIndex();
    if (uiThreadIdx < uiMAX_THREADS)
        iMemContextA[uiThreadIdx] = aeContext;
}

MEM_CONTEXT MemoryContextTracker::GetMemContext() {
    unsigned int uiThreadIdx = GetCurrentThreadIndex();
    return uiThreadIdx < uiMAX_THREADS ? iMemContextA[uiThreadIdx] : MC_CORE_UNKNOWN;
}

bool MemoryContextTracker::IsMemContextChangable() {
    unsigned int uiThreadIdx = GetCurrentThreadIndex();
    return uiThreadIdx < uiMAX_THREADS ? bMemContextChangableA[uiThreadIdx] : false;
}

void MemoryContextTracker::SetMemContextChangable(bool abChangable) {
    unsigned int uiThreadIdx = GetCurrentThreadIndex();
    if (uiThreadIdx < uiMAX_THREADS)
        bMemContextChangableA[uiThreadIdx] = abChangable;
}

bool MemoryContextTracker::IsMemContextChangableByThreadIndex(unsigned int auiThreadIndex) {
    return auiThreadIndex < uiMAX_THREADS ? bMemContextChangableA[auiThreadIndex] : false;
}

void MemoryContextTracker::SetMemContextChangableByThreadIndex(unsigned int auiThreadIndex, bool abChangable) {
    if (auiThreadIndex < uiMAX_THREADS)
        bMemContextChangableA[auiThreadIndex] = abChangable;
}

// MC_TOTAL stands for all contexts.
void MemoryContextTracker::SetStackTraceEnabled(bool abEnabled, MEM_CONTEXT aeContext) {
    if (aeContext < MC_TOTAL) {
        bStackTraceEnabledA[aeContext] = abEnabled;
    } else {
        for (int i = 0; i < aeContext; ++i)
            bStackTraceEnabledA[i] = abEnabled;
    }
}

void MemoryContextTracker::SetCheckPoint(unsigned int auiCheckPoint, MEM_CONTEXT aeContext) {
    BSASSERT(189, auiCheckPoint < 4, "Check point out of range");
    if (aeContext < MC_TOTAL) {
        uiCurrentCheckPointA[aeContext] = auiCheckPoint;
    } else {
        for (int i = 0; i < aeContext; ++i)
            uiCurrentCheckPointA[i] = auiCheckPoint;
    }
}

#endif
