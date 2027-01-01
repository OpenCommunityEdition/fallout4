#include "bscore/imemorymanagerfile.h"
#include "bsdiag/memorytracewritethread.h"
#include "bsdiag/win32/pcpolicy.h"

namespace StackTrace {

void MemoryTraceWrite::WriteToFile(const StackFrameDatum &arTrace) {
    pCaptureOutput->Write(&arTrace.uiDepth, 4);
    pCaptureOutput->Write(&arTrace.eMemOp, 4);
    pCaptureOutput->Write(&arTrace.uiSize, 8);
    pCaptureOutput->Write(&arTrace.pAddress, 8);
    pCaptureOutput->Write(&arTrace.eContext, 4);
    pCaptureOutput->Write(&arTrace, static_cast<unsigned __int64>(arTrace.uiDepth) << 3);
}

}  // namespace StackTrace
