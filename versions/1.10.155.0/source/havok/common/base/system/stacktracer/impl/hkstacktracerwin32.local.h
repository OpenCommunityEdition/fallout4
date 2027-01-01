#pragma once
#include <windows.h>
#include <dbghelp.h>

struct hkStackTracerImpl {
    hkStackTracerImpl();
    ~hkStackTracerImpl();
    void ensureInitialized();
    _RTL_CRITICAL_SECTION m_lock;
    bool m_lockInitialized;
    bool m_needsSymInitialize;
    bool m_initialized;
    HINSTANCE__ *hDbgHelpDll;
    HINSTANCE__ *hKernel32Dll;
    int (*pSymInitialize)(void *, char *, int);
    int (*pSymRefreshModuleList)(void *);
    unsigned long (*pSymGetOptions)();
    unsigned long (*pSymSetOptions)(unsigned long);
    int (*pSymFromAddr)(void *, unsigned __int64, unsigned __int64 *, _SYMBOL_INFO *);
    int (*pStackWalk64)(unsigned long, void *, void *, _tagSTACKFRAME64 *, void *, int (*)(void *, unsigned __int64, void *, unsigned long, unsigned long *), void *(*)(void *, unsigned __int64), unsigned __int64 (*)(void *, unsigned __int64), unsigned __int64 (*)(void *, void *, _tagADDRESS64 *));
    void *(*pSymFunctionTableAccess64)(void *, unsigned __int64);
    unsigned __int64 (*pSymGetModuleBase64)(void *, unsigned __int64);
    int (*pSymGetLineFromAddr64)(void *, unsigned __int64, unsigned __int64 *, _IMAGEHLP_LINE64 *);
    void (*pRtlCaptureContext)(_CONTEXT *);
    unsigned short (*pRtlCaptureStackBackTrace)(unsigned long, unsigned long, void **, unsigned long *);
};
