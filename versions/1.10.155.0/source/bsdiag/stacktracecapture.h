#pragma once
#include <windows.h>
#include <dbghelp.h>
#include "bscore/bstsingleton.h"

namespace StackTrace { class StackTraceInternal; }

namespace StackTrace {

template <class T>
class StackTraceCapture : private T, public BSTSingletonExplicit<StackTrace::StackTraceCapture<T> > {
    // TODO ~StackTraceCapture: DEPENDENT ~StackTraceCapture()
    // TODO StackTraceCapture: DEPENDENT StackTraceCapture(DEPENDENT, DEPENDENT *)
    // TODO CaptureCallStack: DEPENDENT CaptureCallStack(StackTrace::StackFrameDatum &, _CONTEXT *, DEPENDENT)
    // TODO SetStackDepth: DEPENDENT SetStackDepth(DEPENDENT)
    // TODO CaptureCallStackToBuffer: DEPENDENT CaptureCallStackToBuffer(StackTrace::StackFrameDatum &, _tagSTACKFRAME64 *, _CONTEXT *, DEPENDENT)
    // TODO pM_hProcess: its type differs between instantiations, such as ?
    // TODO uiM_dwProcessId: its type differs between instantiations, such as unsigned int
    // TODO uiStackWalkCount: its type differs between instantiations, such as unsigned int
protected:
    StackTrace::StackTraceInternal *pM_sw;
    _tagSTACKFRAME64 s;
};

}  // namespace StackTrace
