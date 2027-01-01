#include "bsdiag/win32/stacktraceinternal.h"

namespace StackTrace {

StackTraceInternal::StackTraceInternal(void *hProcess, unsigned int dwProcessId) {
    m_hProcess = hProcess;
    m_szSymPath = 0;
    m_dwProcessId = dwProcessId;
}

int StackTraceInternal::LoadModules(void *hProcess, unsigned long dwProcessId) {
    if (GetModuleListTH32(hProcess, dwProcessId) != 0)
        return 1;
    return GetModuleListPSAPI(hProcess);
}

}  // namespace StackTrace
