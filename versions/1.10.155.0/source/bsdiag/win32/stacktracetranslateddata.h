#pragma once
#include <windows.h>

namespace StackTrace { struct StackFrameDatum; }

namespace StackTrace {

struct TranslatedData {
protected:
    int CaptureImpl(_CONTEXT *apContext, StackTrace::StackFrameDatum &apTrace, int aiSkipCount);
    void WriteImpl(StackTrace::StackFrameDatum arCallStack);
    ~TranslatedData() {}
};

}  // namespace StackTrace
