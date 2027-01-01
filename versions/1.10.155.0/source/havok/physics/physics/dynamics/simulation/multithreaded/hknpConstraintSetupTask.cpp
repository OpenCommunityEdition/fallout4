#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpconstraintsetuptask.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"

hknpPrepareConstraintsTask::hknpPrepareConstraintsTask(hknpSimulationContext &arHknpSimulationContext,
                                                       hknpConstraintAtomSolverSetup::ConstraintStates *apConstraintStates,
                                                       hknpConstraintAtomSolverSetup::ConstraintGroups *apConstraintGroups) :
                                                       m_simulationContext(arHknpSimulationContext),
                                                       m_constraintStates(apConstraintStates),
                                                       m_activeConstraintGroups(apConstraintGroups) {}

void hknpPrepareConstraintsTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Prepare Constraints";
}

void hknpBuildConstraintJacobiansTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = m_inputType == ACTIVE_CONSTRAINTS ? "Build Active Constraint Jacobians" : "Build Activated Constraint Jacobians";
}
