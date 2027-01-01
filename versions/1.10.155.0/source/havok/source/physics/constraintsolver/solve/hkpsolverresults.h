#pragma once

class hkpSolverResults {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    float getImpulseApplied() const;
    hkpSolverResults();
    void init();
    float m_impulseApplied;  // 0x0
    float m_internalSolverData;  // 0x4
};
