#pragma once
#include <windows.h>
#include <dbghelp.h>
#include "bscore/bsassert.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/newoverloads.inl"
#include "bsdiag/win32/pcpolicy.h"
#include "bsdiag/win32/stacktraceinternal.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsdiag\\StackTraceCapture.h"

namespace StackTrace {

// Walks the stack of a thread of this process. T knows how the platform does it.
template <class T>
class StackTraceCapture : private T, public BSTSingletonExplicit<StackTrace::StackTraceCapture<T> > {
public:
    StackTraceCapture(unsigned long dwProcessId, void *hProcess) {
        AutoMemContext tempMemContext5(MC_DEBUG_DATA, true, BS_FILE, 153);
        pM_hProcess = hProcess;
        pM_sw = new StackTraceInternal(pM_hProcess, dwProcessId);
        uiM_dwProcessId = dwProcessId;
        uiStackWalkCount = eMAX_TRACE;
        pM_sw->Init();
    }

    virtual ~StackTraceCapture() {
        AutoMemContext tempMemContext6(MC_DEBUG_DATA, true, BS_FILE, 177);
        delete pM_sw;
        pM_sw = nullptr;
    }

    void SetStackDepth(unsigned int uiSetDepth) {
        BSASSERT(169, uiSetDepth, "Can't set a depth of zero.");
        uiStackWalkCount = uiSetDepth;
    }

    int CaptureCallStack(StackTrace::StackFrameDatum &rTrace, _CONTEXT *pContext, int iSkipCount) { return CaptureCallStackToBuffer(rTrace, &s, pContext, iSkipCount); }

private:
    int CaptureCallStackToBuffer(StackTrace::StackFrameDatum &rTrace, _tagSTACKFRAME64 *pFrame, _CONTEXT *pContext, int iSkipCount) {
        return this->CaptureCallStackToBufferImpl(rTrace, pContext, iSkipCount, uiStackWalkCount, pFrame, pM_sw);
    }

protected:
    StackTrace::StackTraceInternal *pM_sw;
    _tagSTACKFRAME64 s;
    void *pM_hProcess;
    unsigned int uiM_dwProcessId;
    unsigned int uiStackWalkCount;
};

}  // namespace StackTrace
