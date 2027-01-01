#pragma once
#include "bscore/bstarray.h"
#include "bsdiag/bsexceptionhandler.h"

class BSFixedString;
class BSTArrayHeapAllocator;

class BSWin32ExceptionHandler : public BSExceptionHandler {
public:
    BSWin32ExceptionHandler();
    virtual ~BSWin32ExceptionHandler();
    virtual void HandleAssert(const char *apFile, unsigned int auiLine, const char *apMessage, bool abMemoryAssert);
    virtual void HandleUnknownMemoryContext(const char *apEvent);
    virtual void TriggerUnknownMemoryContextEmail(const char *apEventInfo);
    virtual void DeleteOldTempUnknownMemoryContextFiles();
protected:
    virtual void Initialize();
    virtual void Destroy();
    virtual void AppShuttingDownImpl();
    BSTArray<BSFixedString> HandledAssertsA;
    BSTArray<BSFixedString> HandledUnknownMemoryEventsA;
    BSTArray<BSFixedString> UnknownMemoryFileNamesA;
    BSTArray<BSFixedString> UnknownMemoryOldFileNamesA;
};
