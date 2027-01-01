#pragma once
#include "bscore/bstevent.h"

class BSExceptionHandler;
namespace MemoryTrashing { struct TrashEvent; }
namespace UnknownMemory { struct UnknownMemoryEvent; }

class BSExceptionHandler : public BSTEventSink<MemoryTrashing::TrashEvent>, public BSTEventSink<UnknownMemory::UnknownMemoryEvent> {
public:
    virtual void Initialize() = 0;
    virtual void Destroy() = 0;
    virtual void HandleAssert(const char *, unsigned int, const char *, bool);
    virtual void HandleUnknownMemoryContext(const char *);
    virtual void TriggerUnknownMemoryContextEmail(const char *);
    virtual void DeleteOldTempUnknownMemoryContextFiles();
protected:
    virtual void AppShuttingDownImpl() {}
public:
    virtual ~BSExceptionHandler();
    static BSExceptionHandler &QInstance();
    void SetVersionString(const char *);
    void SetPostMortemBufferFillCallback(void (*)(char *, unsigned int));
    virtual BSEventNotifyControl ProcessEvent(const UnknownMemory::UnknownMemoryEvent &, BSTEventSource<UnknownMemory::UnknownMemoryEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MemoryTrashing::TrashEvent &, BSTEventSource<MemoryTrashing::TrashEvent> *);
    bool QAppShuttingDown() const { return bShuttingDown; }
    void AppShuttingDown() {
        bShuttingDown = true;
        AppShuttingDownImpl();
    }
    bool QHandlingAssert() const { return bHandlingAssert; }
    void SetHandlingAssert(const bool abHandlingAssert);
    bool QCrashAlreadyReported() const { return bCrashReported; }
    void SetCrashReported(const bool abCrashReported);
protected:
    BSExceptionHandler();
    void (*PostMortemBufferFillCallback)(char *, unsigned int);
    char cVersionString[32];
    bool bInitialized;
    bool bExceptionForced;
    bool bShuttingDown;
    bool bHandlingAssert;
    bool bCrashReported;
};
