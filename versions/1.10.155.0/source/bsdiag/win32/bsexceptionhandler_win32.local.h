#pragma once
#include <windows.h>
#include <dbghelp.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstevent.h"

class BSSystemFile;
namespace BSCoreMessage { struct Event; }

namespace {

class StackWalkerInternal;

class StackWalker {
public:
    enum StackWalkOptions {
        RetrieveNone,
        RetrieveSymbol,
        RetrieveLine,
        RetrieveModuleInfo = 4,
        RetrieveFileVersion = 8,
        RetrieveVerbose = 15,
        SymBuildPath,
        SymUseSymSrv = 32,
        SymAll = 48,
        OptionsAll = 63,
    };
    enum CallstackEntryType {
        firstEntry,
        nextEntry,
        lastEntry,
    };
    struct CallstackEntry {
        unsigned __int64 offset;
        char name[2048];
        char undName[2048];
        char undFullName[2048];
        unsigned __int64 offsetFromSmybol;
        unsigned long offsetFromLine;
        unsigned long lineNumber;
        char lineFileName[2048];
        unsigned long symType;
        const char *symTypeString;
        char moduleName[2048];
        unsigned __int64 baseOfImage;
        char loadedImageName[2048];
    };
    typedef int (*PReadProcessMemoryRoutine)(void *, unsigned __int64, void *, unsigned long, unsigned long *, void *);
    virtual ~StackWalker();
protected:
    virtual void OnSymInit(const char *, unsigned long, const char *);
    virtual void OnLoadModule(const char *, const char *, unsigned __int64, unsigned long, unsigned long, const char *, const char *, unsigned __int64);
    virtual void OnCallstackEntry(StackWalker::CallstackEntryType, StackWalker::CallstackEntry &);
    virtual void OnDbgHelpErr(const char *, unsigned long, unsigned __int64);
    virtual void OnOutput(const char *);
public:
    StackWalker(unsigned long, void *, BSSystemFile &);
    StackWalker(BSSystemFile &, int, const char *, unsigned long, void *);
    int LoadModules();
    int ShowCallstack(char *, void *, const _CONTEXT *, unsigned int, BSScrapArray<const char *> *);
protected:
    static int myReadProcMem(void *, unsigned __int64, void *, unsigned long, unsigned long *);
private:
    StackWalker &operator=(const StackWalker &);
protected:
    BSSystemFile &mOutputFile;
    StackWalkerInternal *m_sw;
    void *m_hProcess;
    unsigned long m_dwProcessId;
    int m_modulesLoaded;
    char *m_szSymPath;
    int m_options;
};

class StackWalkerInternal {
public:
    struct IMAGEHLP_MODULE64_V2 {
        unsigned long SizeOfStruct;
        unsigned __int64 BaseOfImage;
        unsigned long ImageSize;
        unsigned long TimeDateStamp;
        unsigned long CheckSum;
        unsigned long NumSyms;
        SYM_TYPE SymType;
        char ModuleName[32];
        char ImageName[256];
        char LoadedImageName[256];
    };
    typedef int (*tSC)(void *);
    typedef void * (*tSFTA)(void *, unsigned __int64);
    typedef int (*tSGLFA)(void *, unsigned __int64, unsigned long *, _IMAGEHLP_LINE64 *);
    typedef unsigned __int64 (*tSGMB)(void *, unsigned __int64);
    typedef int (*tSGMI)(void *, unsigned __int64, StackWalkerInternal::IMAGEHLP_MODULE64_V2 *);
    typedef unsigned long (*tSGO)();
    typedef int (*tSGSFA)(void *, unsigned __int64, unsigned __int64 *, _IMAGEHLP_SYMBOL64 *);
    typedef int (*tSI)(void *, char *, int);
    typedef unsigned __int64 (*tSLM)(void *, void *, char *, char *, unsigned __int64, unsigned long);
    typedef unsigned long (*tSSO)(unsigned long);
    typedef int (*tSW)(unsigned long, void *, void *, _tagSTACKFRAME64 *, void *, int (*)(void *, unsigned __int64, void *, unsigned long, unsigned long *), void * (*)(void *, unsigned __int64), unsigned __int64 (*)(void *, unsigned __int64), unsigned __int64 (*)(void *, void *, _tagADDRESS64 *));
    typedef unsigned long (*tUDSN)(const char *, char *, unsigned long, unsigned long);
    typedef int (*tSGSP)(void *, char *, unsigned long);
private:
    StackWalkerInternal &operator=(const StackWalkerInternal &);
public:
    StackWalkerInternal(StackWalker *, void *, BSSystemFile &);
    ~StackWalkerInternal();
    int Init(const char *);
private:
    int GetModuleListTH32(void *, unsigned long);
    unsigned long LoadModule(void *, const char *, const char *, unsigned __int64, unsigned long);
public:
    int LoadModules(void *, unsigned long);
    int GetModuleInfo(void *, unsigned __int64, StackWalkerInternal::IMAGEHLP_MODULE64_V2 *);
    StackWalker *m_parent;
    HINSTANCE__ *m_hDbhHelp;
    void *m_hProcess;
    char *m_szSymPath;
    BSSystemFile &mOutputFile;
    int (*pSC)(void *);
    void * (*pSFTA)(void *, unsigned __int64);
    int (*pSGLFA)(void *, unsigned __int64, unsigned long *, _IMAGEHLP_LINE64 *);
    unsigned __int64 (*pSGMB)(void *, unsigned __int64);
    int (*pSGMI)(void *, unsigned __int64, StackWalkerInternal::IMAGEHLP_MODULE64_V2 *);
    unsigned long (*pSGO)();
    int (*pSGSFA)(void *, unsigned __int64, unsigned __int64 *, _IMAGEHLP_SYMBOL64 *);
    int (*pSI)(void *, char *, int);
    unsigned __int64 (*pSLM)(void *, void *, char *, char *, unsigned __int64, unsigned long);
    unsigned long (*pSSO)(unsigned long);
    int (*pSW)(unsigned long, void *, void *, _tagSTACKFRAME64 *, void *, int (*)(void *, unsigned __int64, void *, unsigned long, unsigned long *), void * (*)(void *, unsigned __int64), unsigned __int64 (*)(void *, unsigned __int64), unsigned __int64 (*)(void *, void *, _tagADDRESS64 *));
    unsigned long (*pUDSN)(const char *, char *, unsigned long, unsigned long);
    int (*pSGSP)(void *, char *, unsigned long);
};

class AssertHandler : public BSTEventSink<BSCoreMessage::Event> {
    virtual BSEventNotifyControl ProcessEvent(const BSCoreMessage::Event &, BSTEventSource<BSCoreMessage::Event> *);
};

}  // namespace
