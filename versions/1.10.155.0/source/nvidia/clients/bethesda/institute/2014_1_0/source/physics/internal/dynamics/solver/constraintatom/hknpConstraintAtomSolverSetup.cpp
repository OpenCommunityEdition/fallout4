#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.local.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"

namespace hknpConstraintAtomSolverSetup {

void checkActivationConsistency(const hknpBody &bodyA, const hknpBody &bodyB) {}

bool SortConstraintGroup::operator()(const ConstraintGroup &a, const ConstraintGroup &b) {
    return a.m_cost > b.m_cost;
}

}  // namespace hknpConstraintAtomSolverSetup
