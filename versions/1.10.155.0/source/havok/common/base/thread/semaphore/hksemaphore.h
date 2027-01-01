#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkFinishLoadedObjectFlag;
class hkSemaphore;

class hkSemaphore {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSemaphore);
    hkSemaphore(hkFinishLoadedObjectFlag);
    hkSemaphore(int, int, int);
    ~hkSemaphore();
    static void acquire(hkSemaphore *);
    void acquire();
    static void release(hkSemaphore *, int);
    void release(int);
protected:
    void *m_semaphore;
};
