#pragma once
#include <dbghelp.h>
#include <windows.h>

struct hkStackTracerImpl {
    hkStackTracerImpl();
    ~hkStackTracerImpl();
    void ensureInitialized();
    _RTL_CRITICAL_SECTION m_lock;  // 0x0
    bool m_lockInitialized;  // 0x28
    bool m_needsSymInitialize;  // 0x29
    bool m_initialized;  // 0x2a
    HINSTANCE__ * hDbgHelpDll;  // 0x30
    HINSTANCE__ * hKernel32Dll;  // 0x38
    int (*pSymInitialize)(void *, char *, int);  // 0x40
    int (*pSymRefreshModuleList)(void *);  // 0x48
    unsigned long (*pSymGetOptions)();  // 0x50
    unsigned long (*pSymSetOptions)(unsigned long);  // 0x58
    int (*pSymFromAddr)(void *, unsigned __int64, unsigned __int64 *, _SYMBOL_INFO *);  // 0x60
    int (*pStackWalk64)(unsigned long, void *, void *, _tagSTACKFRAME64 *, void *, int (*)(void *, unsigned __int64, void *, unsigned long, unsigned long *), void * (*)(void *, unsigned __int64), unsigned __int64 (*)(void *, unsigned __int64), unsigned __int64 (*)(void *, void *, _tagADDRESS64 *));  // 0x68
    void * (*pSymFunctionTableAccess64)(void *, unsigned __int64);  // 0x70
    unsigned __int64 (*pSymGetModuleBase64)(void *, unsigned __int64);  // 0x78
    int (*pSymGetLineFromAddr64)(void *, unsigned __int64, unsigned __int64 *, _IMAGEHLP_LINE64 *);  // 0x80
    void (*pRtlCaptureContext)(_CONTEXT *);  // 0x88
    unsigned short (*pRtlCaptureStackBackTrace)(unsigned long, unsigned long, void **, unsigned long *);  // 0x90
};
