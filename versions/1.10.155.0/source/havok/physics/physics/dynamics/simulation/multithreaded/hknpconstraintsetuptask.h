#pragma once
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkStringBuf;
class hknpSimulationContext;
class hknpSolverData;
namespace hknpConstraintAtomSolverSetup { struct ConstraintGroups; struct ConstraintStates; }

class hknpPrepareConstraintsTask : public hkTask {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpPrepareConstraintsTask(hknpSimulationContext &, hknpConstraintAtomSolverSetup::ConstraintStates *, hknpConstraintAtomSolverSetup::ConstraintGroups *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    hknpSimulationContext & m_simulationContext;  // 0x10
    hknpConstraintAtomSolverSetup::ConstraintStates * m_constraintStates;  // 0x18
    hknpConstraintAtomSolverSetup::ConstraintGroups * m_activeConstraintGroups;  // 0x20
};

class hknpBuildConstraintJacobiansTask : public hkTask {
public:
    enum InputType {
        ACTIVE_CONSTRAINTS,
        ACTIVATED_CONSTRAINTS,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBuildConstraintJacobiansTask(hknpBuildConstraintJacobiansTask::InputType, hknpSimulationContext &, const hknpConstraintAtomSolverSetup::ConstraintStates *, const hknpConstraintAtomSolverSetup::ConstraintGroups *, hknpSolverData **);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    hknpBuildConstraintJacobiansTask::InputType m_inputType;  // 0x10
    hknpSimulationContext & m_simulationContext;  // 0x18
    const hknpConstraintAtomSolverSetup::ConstraintStates * m_constraintStates;  // 0x20
    const hknpConstraintAtomSolverSetup::ConstraintGroups * m_constraintGroups;  // 0x28
    unsigned int m_currentGroupIndex;  // 0x30
    hkPadSpu<hknpSolverData **> m_solverData;  // 0x38
};
