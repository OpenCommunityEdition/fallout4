#pragma once
#include <windows.h>
#include <dbghelp.h>
#include "bscore/bsspinlock.h"
#include "bscore/memorydefs.h"

namespace StackTrace { class StackTraceInternal; struct StackFrameDatum; }

namespace StackTrace {

enum MemOp {
    Allocate,
    Deallocate,
    Commit,
    Decommit,
    GenericCapture,
};

enum MAX_TRACE {
    eMAX_TRACE = 100,
};

struct StackFrameDatum {
    typedef unsigned __int64 TraceEntryType;
    StackFrameDatum() : uiDepth(0), eMemOp(StackTrace::Allocate) { memset(this, 0, 800); }
    unsigned __int64 Trace[100];
    unsigned int uiDepth;
    StackTrace::MemOp eMemOp;
    unsigned __int64 uiSize;
    void *pAddress;
    MEM_CONTEXT eContext;
};

struct TranslatedLinesSymbols {
    unsigned __int64 StackSize;
    _IMAGEHLP_LINE64 LineArray[100];
    _IMAGEHLP_SYMBOL64 SymbolArray[100];
};

struct PCPolicy {
protected:
    int CaptureCallStackToBufferImpl(StackTrace::StackFrameDatum &arTrace, _CONTEXT *, int aiSkipCount, unsigned int, _tagSTACKFRAME64 *, StackTrace::StackTraceInternal *) {
        arTrace.uiDepth = RtlCaptureStackBackTrace(aiSkipCount, eMAX_TRACE, reinterpret_cast<void **>(arTrace.Trace), nullptr);
        return arTrace.uiDepth;
    }
    StackTrace::StackFrameDatum GetStackFrame();
    ~PCPolicy() {}
private:
    bool InitContext(void *, _CONTEXT &);
    void InitStackFrame(_tagSTACKFRAME64 &, const _CONTEXT &);
    void SysFailMsg();
    BSSpinLock TraceSysLock;
};

}  // namespace StackTrace
