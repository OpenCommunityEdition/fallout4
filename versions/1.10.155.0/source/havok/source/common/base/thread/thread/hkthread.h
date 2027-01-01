#pragma once

struct hkResult;

class hkThread {
public:
    enum Status {
        THREAD_TERMINATED,
        THREAD_RUNNING,
        THREAD_NOT_STARTED,
    };
    typedef void * (*StartFunction)(void *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkThread();
    ~hkThread();
    hkResult startThread(void * (*)(void *), void *, const char *, int);
    void joinThread();
    hkThread::Status getStatus();
    unsigned __int64 getChildThreadId();
    void * getHandle();
    static unsigned __int64 getMyThreadId();
protected:
    void * m_thread;  // 0x0
    unsigned __int64 m_threadId;  // 0x8
};
