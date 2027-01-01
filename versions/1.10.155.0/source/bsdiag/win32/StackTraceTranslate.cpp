#include "bsdiag/win32/stacktracetranslate.h"

namespace StackTrace {

StackTraceTranslate::~StackTraceTranslate() {}

int StackTraceTranslate::PrintCallStack(const StackFrameDatum &arCallStack) {
    return PrintCallStackFromBuffer(arCallStack);
}

}  // namespace StackTrace
