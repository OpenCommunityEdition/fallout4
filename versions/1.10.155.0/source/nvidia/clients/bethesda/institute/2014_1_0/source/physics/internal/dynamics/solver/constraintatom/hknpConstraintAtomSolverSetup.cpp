#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"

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

ConstraintStates::ConstraintStates() {
    m_capacityAndFlags = -2147483648;
    m_data = 0;
    m_size = 0;
    m_numActive = 0;
    m_numReactivated = 0;
}

}  // namespace hknpConstraintAtomSolverSetup
