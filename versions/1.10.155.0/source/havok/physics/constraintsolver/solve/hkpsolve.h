#pragma once

class hkpConstraintInstance;
class hkpSolverResults;
struct hkpImpulseLimitBreachedElem;
struct hkpImpulseLimitBreachedHeader;

struct hkpImpulseLimitBreachedElem {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    unsigned short m_type;  // 0x0
    unsigned short m_isContact;  // 0x2
    hkpConstraintInstance * m_constraintInstance;  // 0x8
    hkpSolverResults * m_solverResult;  // 0x10
};

struct hkpImpulseLimitBreachedHeader {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkpImpulseLimitBreachedElem & getElem(int);
    int m_numBreached;  // 0x0
    hkpImpulseLimitBreachedHeader * m_next;  // 0x8
};
