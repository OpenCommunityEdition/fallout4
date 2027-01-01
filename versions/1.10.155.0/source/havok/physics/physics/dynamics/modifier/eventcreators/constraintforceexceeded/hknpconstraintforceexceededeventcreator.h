#pragma once
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpSimulationThreadContext;
class hkpSolverResults;

class hknpConstraintForceExceededEventCreator : public hknpModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual int getEnabledFunctions();
    virtual void postConstraintExport(const hknpSimulationThreadContext &, const hknpModifier::ConstraintSolverCallbackInput &, hkpSolverResults *);
};
