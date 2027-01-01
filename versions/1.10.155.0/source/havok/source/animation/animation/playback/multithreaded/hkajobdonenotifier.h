#pragma once

class hkSemaphore;

struct hkaJobDoneNotifier {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkaJobDoneNotifier();
    void signal();
    hkSemaphore * m_semaphore;  // 0x0
    unsigned int * m_flag;  // 0x8
};
