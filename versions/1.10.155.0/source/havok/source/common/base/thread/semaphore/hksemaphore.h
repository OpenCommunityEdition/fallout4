#pragma once

class hkFinishLoadedObjectFlag;
class hkSemaphore;

class hkSemaphore {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSemaphore(hkFinishLoadedObjectFlag);
    hkSemaphore(int, int, int);
    ~hkSemaphore();
    static void acquire(hkSemaphore *);
    void acquire();
    static void release(hkSemaphore *, int);
    void release(int);
protected:
    void * m_semaphore;  // 0x0
};
