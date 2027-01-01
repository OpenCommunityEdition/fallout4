#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstsingleton.h"
#include "bsdiag/memorytracewritethread.h"
#include "bsdiag/stacktracecapture.h"
#include "bsdiag/stacktracerecorder.h"
#include "bsdiag/win32/pcpolicy.h"
#include "bsdiag/win32/stacktracetranslate.h"
#include "bsdiag/win32/stacktracetranslateddata.h"

class IMemoryStoreBase;

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSDiag/MemoryTrace.h"

namespace StackTrace {

// Records the stack of every allocation. T captures and writes the stacks of a platform.
template <class T>
class MemoryTrace : private T, public BSTSingletonSDM<StackTrace::MemoryTrace<T>, ::BSTSingletonSDMOpStaticBuffer> {
public:
    MemoryTrace() : bWriteToFile(false), stackTraceCapture(GetCurrentProcessId(), GetCurrentProcess()) {}
    ~MemoryTrace() {}
    int Capture(StackTrace::MemOp aeMemOp, _CONTEXT *aContext, IMemoryStoreBase *apMemoryStore, void *apAddress, unsigned __int64 auiSize, MEM_CATEGORY aecategory);
    void SetWriteToFile(bool abWrite) { bWriteToFile = abWrite; }
    bool QWriteToFile() { return bWriteToFile; }
    void GetCallStack(StackTrace::TranslatedLinesSymbols *, char **, char **);

private:
    void Write(const StackTrace::StackFrameDatum &trace) {
        WritePRE();
        this->WriteImpl(trace);
    }
    void GetSymbolPath(char *, const unsigned int &);
    void CapturePRE(StackTrace::MemOp);
    void WritePRE() { BSASSERT(431, MemoryTraceWrite::QInitialized(), "BSMemTraceWrite is not initialized."); }

    bool bWriteToFile;
    StackTrace::StackTraceCapture<StackTrace::PCPolicy> stackTraceCapture;
    StackTrace::StackTraceRecorder stackTraceRecorder;
    StackTrace::StackTraceTranslate stackTraceTranslate;
};

}  // namespace StackTrace
