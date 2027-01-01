#pragma once

struct hkpSolverElemTemp {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    union {
        float m_impulseApplied;  // 0x0
        float m_usedImpulseFactor;  // 0x0
    };
};
