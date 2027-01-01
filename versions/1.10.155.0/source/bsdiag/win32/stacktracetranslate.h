#pragma once
#include <windows.h>
#include <dbghelp.h>
#include "bscore/bstsingleton.h"

namespace StackTrace { class StackFrameInfo; class StackTraceInternal; class StackTraceTranslate; struct StackFrameDatum; }

namespace StackTrace {

class StackTraceTranslate : public BSTSingletonExplicit<StackTrace::StackTraceTranslate> {
public:
    virtual ~StackTraceTranslate();
    StackTraceTranslate();
    int PrintCallStack(const StackTrace::StackFrameDatum &arCallStack);
    void TranslateCallStack(const StackTrace::StackFrameDatum &arCallStack);
    int CrashDump(_EXCEPTION_POINTERS *apExp, const char *apFileName, bool abDumpHeap);
private:
    void GetStackFrameInfo(void *apM_hProcess, unsigned __int64 auiStackFrame, StackTrace::StackFrameInfo *apRetInfo);
    void TranslateStackFrameInfo(void *apM_hProcess, unsigned __int64 auiStackFrame, StackTrace::StackFrameInfo *apRetInfo, _IMAGEHLP_SYMBOL64 *Trace);
    void PrintStackFrame(StackTrace::StackFrameInfo &auiStackFrame, char *apBuffer, int aiBufferMaxLength);
    void PrintStackFrame(StackTrace::StackFrameInfo &arEntry);
    void PrintStackFrame(unsigned __int64 auiStackFrame, char *apBuffer, int aiBufferMaxLength);
    int PrintCallStackFromBuffer(const StackTrace::StackFrameDatum &arCallStack);
    static StackTrace::StackTraceInternal *m_sw;
};

}  // namespace StackTrace
