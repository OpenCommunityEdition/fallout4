#include "bsdiag/win32/stacktraceinternal.h"

namespace StackTrace {

int StackTraceInternal::LoadModules(void *hProcess, unsigned long dwProcessId) {
    if (GetModuleListTH32(hProcess, dwProcessId) != 0)
        return 1;
    return GetModuleListPSAPI(hProcess);
}

}  // namespace StackTrace
