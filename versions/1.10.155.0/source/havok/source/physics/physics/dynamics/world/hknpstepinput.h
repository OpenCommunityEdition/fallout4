#pragma once

class hkBlockStreamAllocator;
class hkThreadPool;

struct hknpStepInput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpStepInput();
    void calcNumberOfThreads(const hkThreadPool *);
    float m_deltaTime;  // 0x0
    hkBlockStreamAllocator * m_stepLocalStreamAllocator;  // 0x8
    int m_numCpuThreads;  // 0x10
    int m_numSpuThreads;  // 0x14
};
