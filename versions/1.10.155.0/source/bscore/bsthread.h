#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bstevent.h"

class BSThread;
namespace BSThreadEvent { struct ThreadEvent; }

class BSThread {
public:
    enum StackSize {
        SS_16K = 0x4000,
        SS_32K = 0x8000,
        SS_64K = 0x10000,
        SS_128K = 0x20000,
        SS_256K = 0x40000,
        SS_512K = 0x80000,
        SS_1024K = 0x100000,
        INHERIT_MAIN = 0,
        SMALL_STACK_SIZE = 0x4000,
        MEDIUM_STACK_SIZE = 0x8000,
        LARGE_STACK_SIZE = 0x10000,
        MAINTHREAD_STACK_SIZE = 0x20000,
        VERY_LARGE_STACK_SIZE = 0x40000,
    };
    virtual ~BSThread();
    virtual unsigned int ThreadProc();
private:
    BSThread(const BSThread &);
public:
    BSThread();
    bool Initialize(BSThread::StackSize aeStackSize, const char *apName);
    void Close();
    void Exit(unsigned __int64 auiReturnCode);
    void SetThreadProcessor(unsigned int);
    void SetThreadPriority(int aiPriority);
    bool QIsThreadActive() const volatile { return bThreadIsActive; }
    unsigned int GetThreadID() const { return m_ThreadID; }
    void SetName(const char *apName);
    unsigned int CallThreadProc();
    static bool QAllowAffinity() { return bAllowAffinityS; }
    void *QHandle() { return m_ThreadHandle; }
private:
    BSThread &operator=(const BSThread &);
    static bool bAllowAffinityS;
public:
    BSCriticalSection CriticalSection;
protected:
    void *m_ThreadHandle;
    void *m_ParentHandle;
    unsigned int m_ThreadID;
    unsigned int m_ParentID;
    volatile bool bThreadIsActive;
};

namespace BSThreadEvent {

enum Event {
    BSTE_ON_STARTUP,
    BSTE_ON_SHUTDOWN,
};

struct ThreadEvent {
protected:
    ThreadEvent(const BSThreadEvent::ThreadEvent &);
public:
    ThreadEvent(BSThread *apThread, BSThreadEvent::Event aeEventType) : pThread(apThread), eInstance(aeEventType) {}
protected:
    BSThreadEvent::ThreadEvent &operator=(const BSThreadEvent::ThreadEvent &);
public:
    const BSThread *pThread;
    const BSThreadEvent::Event eInstance;
};

}  // namespace BSThreadEvent
