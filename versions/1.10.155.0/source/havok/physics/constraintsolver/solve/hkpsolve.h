#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpConstraintInstance;
class hkpSolverResults;
struct hkpImpulseLimitBreachedElem;
struct hkpImpulseLimitBreachedHeader;

struct __declspec(align(16)) hkpImpulseLimitBreachedElem {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpImpulseLimitBreachedElem);
    unsigned short m_type;
    unsigned short m_isContact;
    hkpConstraintInstance *m_constraintInstance;
    hkpSolverResults *m_solverResult;
};

struct hkpImpulseLimitBreachedHeader {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpImpulseLimitBreachedHeader);
    hkpImpulseLimitBreachedElem &getElem(int);
    int m_numBreached;
    hkpImpulseLimitBreachedHeader *m_next;
};
