#pragma once
#include "bscore/bstsingleton.h"
#include "bsdiag/stacktracecapture.h"
#include "bsdiag/stacktracerecorder.h"
#include "bsdiag/win32/pcpolicy.h"
#include "bsdiag/win32/stacktracetranslate.h"

namespace StackTrace { struct PCPolicy; }

namespace StackTrace {

template <class T>
class MemoryTrace : private T, public BSTSingletonSDM<StackTrace::MemoryTrace<T>, BSTSingletonSDMOpStaticBuffer> {
    // TODO MemoryTrace: DEPENDENT MemoryTrace()
    // TODO ~MemoryTrace: DEPENDENT ~MemoryTrace()
    // TODO Capture: DEPENDENT Capture(StackTrace::MemOp, _CONTEXT *, IMemoryStoreBase *, DEPENDENT *, DEPENDENT, MEM_CATEGORY)
    // TODO SetWriteToFile: DEPENDENT SetWriteToFile(DEPENDENT)
    // TODO QWriteToFile: DEPENDENT QWriteToFile()
    // TODO GetCallStack: DEPENDENT GetCallStack(StackTrace::TranslatedLinesSymbols *, DEPENDENT **, DEPENDENT **)
    // TODO Write: DEPENDENT Write(const StackTrace::StackFrameDatum &)
    // TODO GetSymbolPath: DEPENDENT GetSymbolPath(DEPENDENT *, const DEPENDENT &)
    // TODO CapturePRE: DEPENDENT CapturePRE(StackTrace::MemOp)
    // TODO WritePRE: DEPENDENT WritePRE()
    // TODO bWriteToFile: its type differs between instantiations, such as bool
    StackTrace::StackTraceCapture<StackTrace::PCPolicy> stackTraceCapture;
    StackTrace::StackTraceRecorder stackTraceRecorder;
    StackTrace::StackTraceTranslate stackTraceTranslate;
};

}  // namespace StackTrace
