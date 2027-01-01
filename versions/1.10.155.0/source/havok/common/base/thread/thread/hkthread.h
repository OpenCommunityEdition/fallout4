#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkResult;

class hkThread {
public:
    enum Status {
        THREAD_TERMINATED,
        THREAD_RUNNING,
        THREAD_NOT_STARTED,
    };
    typedef void *(*StartFunction)(void *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkThread);
    hkThread();
    ~hkThread();
    hkResult startThread(void *(*)(void *), void *, const char *, int);
    void joinThread();
    Status getStatus();
    unsigned __int64 getChildThreadId();
    void *getHandle();
    static unsigned __int64 getMyThreadId();
protected:
    void *m_thread;
    unsigned __int64 m_threadId;
};
