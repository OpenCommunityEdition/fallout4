#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.local.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

namespace hknpConstraintAtomSolverSetup { void buildJacobiansMt(const hknpSimulationThreadContext &tl, hknpWorld *world, hknpConstraint *constraints, const hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerHeapAllocator> &states, int firstIndex, int lastIndex, hknpCsAtomJacGrid &grid, hkBlockStream<unsigned char> *stream, hkBlockStream<unsigned char> *solverTempsStream, hknpCdPairStream *activePairStream); }

namespace hknpConstraintAtomSolverSetup {

void checkActivationConsistency(const hknpBody &bodyA, const hknpBody &bodyB) {}

bool SortReactivatedConstraintState::operator()(const ConstraintState &a, const ConstraintState &b) {
    if (a.m_linkIndex != b.m_linkIndex)
        return a.m_linkIndex < b.m_linkIndex;
    return a.m_constraintId.value() < b.m_constraintId.value();
}

bool SortConstraintGroup::operator()(const ConstraintGroup &a, const ConstraintGroup &b) {
    return a.m_cost > b.m_cost;
}

void buildJacobianMt(const hknpSimulationThreadContext &tl, hknpWorld *world, hknpConstraint *constraint, hknpCsAtomJacGrid &grid,
    hkBlockStream<unsigned char> *stream, hkBlockStream<unsigned char> *tempsStream, hknpCdPairStream *activeStream) {
    ConstraintStates states;
    states.init(world, constraint, 1);
    buildJacobiansMt(tl, world, constraint, states, 0, states.getSize() - 1, grid, stream, tempsStream,
        activeStream);
}

ConstraintStates::ConstraintStates() {
    m_capacityAndFlags = -2147483648;
    m_data = 0;
    m_size = 0;
    m_numActive = 0;
    m_numReactivated = 0;
}

}  // namespace hknpConstraintAtomSolverSetup

void hknpConstraintAtomSolverSetup::ConstraintStates::clearAndDeallocate() {
    _clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
    m_numActive = 0;
    m_numReactivated = 0;
}
