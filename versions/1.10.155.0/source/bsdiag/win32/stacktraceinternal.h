#pragma once

namespace StackTrace { struct STACKTRACE_MODULE; }

namespace StackTrace {

class StackTraceInternal {
public:
    StackTraceInternal(void *hProcess, unsigned int dwProcessId);
    ~StackTraceInternal();
    int Init();
    void OnDbgHelpErr(const char *szFuncName, unsigned long gle, unsigned __int64 addr);
    void OnOutput(const char *buffer);
    int LoadModules(void *hProcess, unsigned long dwProcessId);
    int GetModuleInfo(void *hProcess, unsigned __int64 baseAddr, StackTrace::STACKTRACE_MODULE *pModuleInfo);
    void BuildSearchPath(char *szSymPath, int nSymPathLen);
    static int myReadProcMem(void *hProcess, unsigned __int64 qwBaseAddress, void *lpBuffer, unsigned long nSize, unsigned long *lpNumberOfBytesRead);
private:
    int GetModuleListTH32(void *hProcess, unsigned long pid);
    int GetModuleListPSAPI(void *hProcess);
    void LoadModule(void *hProcess, const char *img, const char *mod, unsigned __int64 baseAddr, unsigned long size);
    void *m_hProcess;
    unsigned long m_dwProcessId;
    int m_modulesLoaded;
    char *m_szSymPath;
};

}  // namespace StackTrace
