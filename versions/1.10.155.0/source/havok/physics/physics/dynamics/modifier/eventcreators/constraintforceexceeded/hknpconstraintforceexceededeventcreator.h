#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"

class hknpSimulationThreadContext;
class hkpSolverResults;

class hknpConstraintForceExceededEventCreator : public hknpModifier {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConstraintForceExceededEventCreator);
    virtual int getEnabledFunctions() { return 64; }
    virtual void postConstraintExport(const hknpSimulationThreadContext &, const hknpModifier::ConstraintSolverCallbackInput &, hkpSolverResults *);
};
