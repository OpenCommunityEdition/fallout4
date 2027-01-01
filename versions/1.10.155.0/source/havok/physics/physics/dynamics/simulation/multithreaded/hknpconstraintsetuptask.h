#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkStringBuf;
class hknpSimulationContext;
class hknpSolverData;
namespace hknpConstraintAtomSolverSetup { struct ConstraintGroups; struct ConstraintStates; }

class __declspec(align(16)) hknpPrepareConstraintsTask : public hkTask {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpPrepareConstraintsTask);
    hknpPrepareConstraintsTask(hknpSimulationContext &, hknpConstraintAtomSolverSetup::ConstraintStates *, hknpConstraintAtomSolverSetup::ConstraintGroups *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    hknpSimulationContext &m_simulationContext;
    hknpConstraintAtomSolverSetup::ConstraintStates *m_constraintStates;
    hknpConstraintAtomSolverSetup::ConstraintGroups *m_activeConstraintGroups;
};

class hknpBuildConstraintJacobiansTask : public hkTask {
public:
    enum InputType {
        ACTIVE_CONSTRAINTS,
        ACTIVATED_CONSTRAINTS,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpBuildConstraintJacobiansTask);
    hknpBuildConstraintJacobiansTask(InputType, hknpSimulationContext &, const hknpConstraintAtomSolverSetup::ConstraintStates *, const hknpConstraintAtomSolverSetup::ConstraintGroups *, hknpSolverData **);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    InputType m_inputType;
    hknpSimulationContext &m_simulationContext;
    const hknpConstraintAtomSolverSetup::ConstraintStates *m_constraintStates;
    const hknpConstraintAtomSolverSetup::ConstraintGroups *m_constraintGroups;
    unsigned int m_currentGroupIndex;
    hkPadSpu<hknpSolverData **> m_solverData;
};
