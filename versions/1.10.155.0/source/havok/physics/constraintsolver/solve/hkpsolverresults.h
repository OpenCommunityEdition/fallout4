#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpSolverResults {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolverResults);
    float getImpulseApplied() const;
    hkpSolverResults();
    void init();
    float m_impulseApplied;
    float m_internalSolverData;
};

#include "havok/physics/constraintsolver/solve/hkpsolverresults.inl"
